import json
import tempfile
import time
import unittest
from unittest.mock import patch

from qq_cf_bot.config import Config
from qq_cf_bot.core import ChallengeService
from qq_cf_bot.models import CFContest, CFProblem
from qq_cf_bot.webapp import WebApplication


class RankingsTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        with patch.dict("os.environ", {"BOT_DATA_DIR": self.temp.name, "JUDGE_ENABLED": "false", "CF_SUBMIT_ENABLED": "false"}, clear=True):
            config = Config.from_env()
        self.web = WebApplication(config, ChallengeService(config))
        self.store = self.web.service.store
        self.user = self.store.create_web_user("alice", "Alice", "unused")["id"]
        self.other = self.store.create_web_user("bob", "Bob", "unused")["id"]

    def tearDown(self):
        self.temp.cleanup()

    def test_counts_cover_all_four_sources_and_merge_mirrors(self):
        regional = self.web.regionals.store
        alias, pid = next((alias, pid) for alias, pid in regional.aliases.items() if alias.startswith("codeforces:"))
        cf = alias.split(":", 1)[1]
        problem = CFProblem(int(cf[:-1]), cf[-1], "Problem", 2000, ())
        self.store.record_submission(-1, self.user, "Alice", problem, "思路", True, "ok")
        self.store.record_submission(-1, self.user, "Alice", problem, "再一次", True, "ok")
        self.store.record_submission(12345, self.other, "QQ Bob", problem, "QQ 记录", True, "ok")
        vp = CFProblem(99999, "A", "VP", 1800, ())
        session = self.store.create_web_contest_session(self.user, CFContest(99999, "Contest", "FINISHED", 7200), "div2", [vp])
        self.store.record_submission(-1, self.user, "Alice", vp, "VP 口胡", True, "ok", ranked=False)
        self.store.record_web_contest_attempt(session["id"], self.user, vp.cf_id, "oral", True)
        self.web.personal_lists.create(self.user, "题单", f"CF{cf} P1001 P1002")
        with regional.connect() as db:
            db.execute("insert into regional_attempts(user_id,problem_id,request_id,kind,body,accepted,verdict,reason,created_at) values(?,?,'r','oral','',1,'ORAL_ACCEPTED','','2026-01-01')", (self.user, pid))
            for row in db.execute("select id,problem_key from personal_list_entries").fetchall():
                if row["problem_key"] == "luogu:P1002":
                    db.execute("update personal_list_entries set status='done' where id=?", (row["id"],))
                    continue
                db.execute("insert into personal_list_attempts(entry_id,request_id,body,accepted,reason,created_at) values(?,'a','',1,'','2026-01-01')", (row["id"],))
        result = self.web.rankings.build()
        alice = next(item for item in result["oral"] if item["userId"] == self.user)
        self.assertEqual({key: alice[key] for key in ("total", "single", "contest", "regional", "lists")}, {"total": 3, "single": 1, "contest": 1, "regional": 1, "lists": 2})
        bob = next(item for item in result["oral"] if item["userId"] == self.other)
        self.assertEqual(bob["total"], 0)
        self.assertEqual(next(item for item in result["regional"] if item["userId"] == self.user)["oral"], 1)

    def test_regional_union_uses_real_ac_and_valid_onsite_evidence(self):
        regional = self.web.regionals.store
        alias, pid = next((alias, pid) for alias, pid in regional.aliases.items() if alias.startswith("codeforces:"))
        with regional.connect() as db:
            db.execute("insert into regional_evidence values(?, 'test', '1', ?, 'AC', 0, 'codeforces', 'handle')", (self.user, alias))
            db.execute("insert into regional_attempts(user_id,problem_id,request_id,kind,body,accepted,verdict,reason,created_at) values(?,?,'fake','code','',1,'MODEL_PASS','','2026-01-01')", (self.other, pid))
            body = {"identity": {"status": "approved", "verified_until": time.time() + 600}, "problems": {pid: {"personal": False, "team": False, "onsite": True, "attempted": True}}}
            db.execute("insert into cpc_wall_links values(?,?,?,?,'')", (self.user, "test", json.dumps(body), int(time.time())))
        rows = self.web.rankings.build()["regional"]
        alice = next(item for item in rows if item["userId"] == self.user)
        self.assertEqual((alice["total"], alice["code"], alice["onsite"]), (1, 1, 1))
        self.assertEqual(next(item for item in rows if item["userId"] == self.other)["total"], 0)
        with regional.connect() as db:
            db.execute("update cpc_wall_links set checked=0")
            db.execute("delete from regional_evidence")
        self.assertEqual(next(item for item in self.web.rankings.build()["regional"] if item["userId"] == self.user)["total"], 0)

    def test_all_users_are_returned_and_tied_ranks_are_equal(self):
        for index in range(52):
            self.store.create_web_user(f"user{index}", f"User {index}", "unused")
        result = self.web.rankings.build()
        self.assertEqual(len(result["oral"]), 54)
        self.assertEqual({item["rank"] for item in result["oral"]}, {1})
