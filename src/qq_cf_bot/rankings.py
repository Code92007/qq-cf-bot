"""Site-wide counts derived from accepted evidence, independent of Rating."""
from __future__ import annotations

import threading
import time
from collections import defaultdict

from .personal_lists import _progress_key


class SiteRankings:
    def __init__(self, web):
        self.web = web
        self.lock = threading.Lock()
        self.cached = None
        self.cached_at = 0

    def state(self):
        with self.lock:
            if self.cached is not None and time.monotonic() - self.cached_at < 30:
                return self.cached
            self.cached = self.build()
            self.cached_at = time.monotonic()
            return self.cached

    def invalidate(self):
        with self.lock:
            self.cached = None

    def build(self):
        store = self.web.regionals.store
        aliases = {_progress_key(key): value for key, value in store.aliases.items()}
        def canonical(key):
            key = _progress_key(key)
            return aliases.get(key, key)
        sources = defaultdict(lambda: {key: set() for key in ("single", "contest", "regional", "lists")})
        with store.connect() as db:
            users = [dict(row) for row in db.execute("select id,display_name from web_users order by id")]
            # VP acceptance is also retained here, including completed sessions.
            for row in db.execute("""select s.user_id,p.cf_id from web_contest_session_problems p
                join web_contest_sessions s on s.id=p.session_id where p.oral_accepted_at<>''"""):
                sources[row["user_id"]]["contest"].add(canonical("codeforces:" + row["cf_id"]))
            for row in db.execute("""select a.user_id,a.cf_id,exists(
                select 1 from web_contest_sessions s join web_contest_session_problems p on p.session_id=s.id
                where cast(s.user_id as text)=a.user_id and p.cf_id=a.cf_id and p.oral_accepted_at<>''
                and a.created_at>=s.started_at and (s.ended_at='' or a.created_at<=s.ended_at)
                ) as in_vp from submissions a where a.group_id='-1' and a.accepted=1"""):
                source = "contest" if row["in_vp"] else "single"
                sources[int(row["user_id"])][source].add(canonical("codeforces:" + row["cf_id"]))
            for row in db.execute("select user_id,problem_id from regional_attempts where kind='oral' and accepted=1"):
                sources[row["user_id"]]["regional"].add(row["problem_id"])
            for row in db.execute("""select l.owner_id,e.problem_key from personal_list_attempts a
                join personal_list_entries e on e.id=a.entry_id join personal_lists l on l.id=e.list_id
                where a.accepted=1"""):
                sources[row["owner_id"]]["lists"].add(canonical(row["problem_key"]))
        oral, regional = [], []
        for user in users:
            uid = user["id"]
            counts = sources[uid]
            oral.append({"userId": uid, "displayName": user["display_name"],
                **{key: len(values) for key, values in counts.items()}, "total": len(set().union(*counts.values()))})
            progress = store.progress(uid)
            regional.append({"userId": uid, "displayName": user["display_name"],
                "oral": sum(bool(p["oral"]) for p in progress.values()),
                "code": sum(bool(p["code"]) for p in progress.values()),
                "onsite": sum(bool(p["onsite"]) for p in progress.values()),
                "total": sum(bool(p["oral"] or p["code"] or p["onsite"]) for p in progress.values())})
        for rows in (oral, regional):
            rows.sort(key=lambda row: (-row["total"], row["userId"]))
            last, rank = None, 0
            for index, row in enumerate(rows, 1):
                if row["total"] != last:
                    rank = index
                    last = row["total"]
                row["rank"] = rank
        return {"oral": oral, "regional": regional, "regionalProblems": len(store.problems),
                "refreshSeconds": 30}
