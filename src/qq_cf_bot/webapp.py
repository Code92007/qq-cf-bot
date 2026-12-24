from __future__ import annotations

import hashlib
import hmac
import html
import json
import logging
import re
import secrets
import threading
from collections import Counter
from datetime import datetime, timedelta, timezone
from html.parser import HTMLParser
from http.cookies import SimpleCookie
from pathlib import Path
from typing import Any, Dict, Optional
from urllib.parse import parse_qs, quote, urlsplit

from .config import Config
from .core import ChallengeActor, ChallengeError, ChallengeService, SubmissionOutcome, parse_problem_id
from .models import ActiveProblem, CodeSubmission, ProblemStatement, UserStat
from .rating import leaderboard_rating
from .renderer import _markdown_to_html
from .security import redact_sensitive_text


LOGGER = logging.getLogger(__name__)

_SESSION_COOKIE = "cf_session"
_WEB_LEADERBOARD_ID = -1
_WEB_SCOPE_OFFSET = 1_000_000_000_000
_WEB_CONTEST_SCOPE_OFFSET = 2_000_000_000_000
_USERNAME_RE = re.compile(r"[A-Za-z0-9_-]{3,24}")
_LANGUAGES = {"cpp", "c", "java", "py", "python"}
_CONTEST_CATEGORIES = {"div2", "div1", "gym"}
_DEFAULT_GIVEUP_MINUTES = 90
_MIN_GIVEUP_MINUTES = 20
_MAX_GIVEUP_MINUTES = 240
_DEFAULT_TAG_UNLOCK_MINUTES = 10
_DEFAULT_FIRST_HINT_MINUTES = 20
_DEFAULT_HINT_INTERVAL_MINUTES = 10
_DEFAULT_HINT_COUNT = 0
_MAX_ASSISTANCE_MINUTES = 240
_MAX_HINT_INTERVAL_MINUTES = 120
_MAX_HINT_COUNT = 6
_DUMMY_PASSWORD_HASH = "pbkdf2_sha256$310000$00000000000000000000000000000000$" + ("00" * 32)


class WebApplication:
    def __init__(self, config: Config, service: ChallengeService) -> None:
        self.config = config
        self.service = service
        self.static_dir = Path(__file__).with_name("web")
        self._locks: Dict[int, threading.Lock] = {}
        self._locks_guard = threading.Lock()
        from .regional import RegionalApplication
        self.regionals = RegionalApplication(self)
        from .problem_pool import ProblemPool
        self.pool = ProblemPool(self)
        from .unfinished import UnfinishedPool
        self.unfinished = UnfinishedPool(self)
        from .iceberg import IcebergAchievements
        self.iceberg = IcebergAchievements(self)
        from .personal_lists import PersonalLists
        self.personal_lists = PersonalLists(self)
        from .factory import EditorialFactory
        self.factory = EditorialFactory(self)
        from .rankings import SiteRankings
        self.rankings = SiteRankings(self)
        from .classics import ClassicProblems
        self.classics = ClassicProblems(self)

    def handle_get(self, handler, path: str) -> bool:
        if not self.config.web_enabled:
            return False
        try:
            if path in {"/classics", "/classics/"}:
                self._static(handler, "classics.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/classics/progress":
                self._json(handler, self.classics.state(self._require_session(handler)))
                return True
            if path in {"/unfinished", "/unfinished/"}:
                self._static(handler, "unfinished.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path in {"/api/unfinished", "/api/unfinished/entry"}:
                session = self._require_session(handler)
                query = {key: values[0] for key, values in parse_qs(urlsplit(getattr(handler, "path", "")).query).items()}
                result = (self.unfinished.listing(session, query) if path == "/api/unfinished"
                          else self.unfinished.entry(int(session["user_id"]), query.get("id", "")))
                self._json(handler, result)
                return True
            if path in {"/rankings", "/rankings/"}:
                self._static(handler, "rankings.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/rankings":
                self._json(handler, self.rankings.state())
                return True
            if path in {"/factory", "/factory/"}:
                self._static(handler, "factory.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/factory" or path.startswith("/api/factory/"):
                session = self._require_session(handler)
                user = int(session["user_id"])
                query = parse_qs(urlsplit(getattr(handler, "path", "")).query)
                result = self.factory.state(user) if path == "/api/factory" else self.factory.get(user, path.rsplit("/", 1)[-1], query.get("id", [""])[0])
                self._json(handler, result)
                return True
            if path.startswith("/vendor/katex/"):
                relative = Path(path.removeprefix("/"))
                target = (self.static_dir / relative).resolve()
                vendor = (self.static_dir / "vendor" / "katex").resolve()
                types = {".js": "text/javascript; charset=utf-8", ".css": "text/css; charset=utf-8", ".woff2": "font/woff2"}
                if vendor in target.parents and target.is_file() and target.suffix in types:
                    self._static(handler, str(relative), types[target.suffix])
                    return True
                return False
            if path in {"/lists", "/lists/"}:
                self._static(handler, "lists.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/lists":
                session = self._require_session(handler)
                self._json(handler, self.personal_lists.state(int(session["user_id"])))
                return True
            if path == "/api/lists/entries":
                session = self._require_session(handler)
                query = parse_qs(urlsplit(getattr(handler, "path", "")).query)
                self._json(handler, self.personal_lists.listing(int(session["user_id"]), query.get("id", [""])[0]))
                return True
            if path in {"/iceberg", "/iceberg/"}:
                self._static(handler, "iceberg.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path in {"/api/iceberg/progress", "/api/iceberg/recommendations"}:
                session = self._require_session(handler)
                if path.endswith("recommendations"):
                    result = self.iceberg.recommendations(session, handler)
                else:
                    teams = parse_qs(urlsplit(getattr(handler, "path", "")).query).get("teams") == ["1"]
                    result = self.iceberg.state(session, teams)
                self._json(handler, result)
                return True
            if path == "/api/pool":
                session = self._require_session(handler)
                self._json(handler, self.pool.get(handler, session))
                return True
            if path in {"/pool", "/pool/"}:
                self._static(handler, "pool.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/regional-catalog":
                store = self.regionals.store
                self._json(handler, {"difficulty": store.difficulties(), "ratingRelease": store.rating_metadata(), "contests": store.contests, "years": sorted({c["year"] for c in store.contests}, reverse=True), "verifiedAt": store.catalog.get("verified_at"), "editorialContests": store.editorials.coverage(store.contests)})
                return True
            if path == "/api/regionals/editorials.md":
                query = parse_qs(urlsplit(getattr(handler, "path", "")).query, keep_blank_values=True)
                ids = query.get("contest", [])
                contest = next((c for c in self.regionals.store.contests if ids == [c['id']]), None)
                if contest is None:
                    raise ChallengeError('contest_not_found', '比赛不存在。', 404)
                if contest['id'] == 'icpc-2026-上海':
                    self._require_session(handler)
                body = self.regionals.store.editorials.contest_markdown(contest).encode('utf-8')
                filename = quote(contest['id'] + '-题解.md', safe='')
                handler.send_response(200)
                self._security_headers(handler)
                handler.send_header('Content-Type', 'text/markdown; charset=utf-8')
                handler.send_header('Content-Disposition', f"attachment; filename=editorials.md; filename*=UTF-8''{filename}")
                handler.send_header('Cache-Control', 'no-store')
                handler.send_header('Content-Length', str(len(body)))
                handler.end_headers()
                handler.wfile.write(body)
                return True
            if path == "/api/regionals":
                session = self._require_session(handler)
                self._json(handler, self.regionals.state(session))
                return True
            if path in {"/regionals", "/regionals/"}:
                self._static(handler, "regionals.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if path == "/api/state":
                session = self._require_session(handler)
                self._json(handler, self._state(session))
                return True
            if path == "/api/ac-records":
                session = self._require_session(handler)
                self._json(handler, self._ac_records(session))
                return True
            if path == "/api/leaderboard":
                self._json(handler, {"leaderboard": self._leaderboard()})
                return True
            if path in {"/", "/index.html"}:
                self._static(handler, "index.html", "text/html; charset=utf-8", no_cache=True)
                return True
            if re.fullmatch(r"/statement-(?:xiamen|shanghai)-2026-(?:[A-M]\.pdf|page-[0-9]{2}\.png)", path):
                filename = path[1:]
                login_required = filename.startswith("statement-shanghai-")
                if login_required:
                    self._require_session(handler)
                if (self.static_dir / filename).is_file():
                    content_type = "application/pdf" if filename.endswith(".pdf") else "image/png"
                    self._static(handler, filename, content_type, no_cache=login_required)
                    return True
            static_files = {
                "/classics.js": ("classics.js", "text/javascript; charset=utf-8"),
                "/classics-core.js": ("classics-core.js", "text/javascript; charset=utf-8"),
                "/classics-base.css": ("classics-base.css", "text/css; charset=utf-8"),
                "/classics.css": ("classics.css", "text/css; charset=utf-8"),
                "/classics-data.json": ("classics-data.json", "application/json; charset=utf-8"),
                "/statement-nov17-2026-problem_25335_1.png": ("statement-nov17-2026-problem_25335_1.png", "image/png"),
                "/statement-nov17-2026-problem_25336_1.png": ("statement-nov17-2026-problem_25336_1.png", "image/png"),
                "/statement-nov17-2026-problem_25336_2.png": ("statement-nov17-2026-problem_25336_2.png", "image/png"),
                "/statement-nov17-2026-problem_25340_1.png": ("statement-nov17-2026-problem_25340_1.png", "image/png"),
                "/statement-nov17-2026-problem_25340_2.png": ("statement-nov17-2026-problem_25340_2.png", "image/png"),
                "/statement-nov17-2026-problem_25341_1.png": ("statement-nov17-2026-problem_25341_1.png", "image/png"),
                "/statement-nov17-2026-problem_25341_2.png": ("statement-nov17-2026-problem_25341_2.png", "image/png"),
                "/statement-nov17-2026-problem_25341_3.png": ("statement-nov17-2026-problem_25341_3.png", "image/png"),
                "/statement-nov17-2026-problem_25405_1.png": ("statement-nov17-2026-problem_25405_1.png", "image/png"),
                "/statement-nov17-2026-problem_25414_3.png": ("statement-nov17-2026-problem_25414_3.png", "image/png"),
                "/statement-nov17-2026-problem_25415_1.png": ("statement-nov17-2026-problem_25415_1.png", "image/png"),
                "/statement-nov17-2026-problem_25415_2.png": ("statement-nov17-2026-problem_25415_2.png", "image/png"),
                "/statement-nov17-2026-problem_25415_3.png": ("statement-nov17-2026-problem_25415_3.png", "image/png"),
                "/statement-nanjing-2026-problem_24854_1.jpg": ("statement-nanjing-2026-problem_24854_1.jpg", "image/jpeg"),
                "/statement-nanjing-2026-problem_24859_1.jpg": ("statement-nanjing-2026-problem_24859_1.jpg", "image/jpeg"),
                "/statement-nanjing-2026-problem_24866_1.png": ("statement-nanjing-2026-problem_24866_1.png", "image/png"),
                "/unfinished.js": ("unfinished.js", "text/javascript; charset=utf-8"),
                "/unfinished.css": ("unfinished.css", "text/css; charset=utf-8"),
                "/statement-leshan-2026-e-path.png": ("statement-leshan-2026-e-path.png", "image/png"),
                "/statement-leshan-2026-k-hull.png": ("statement-leshan-2026-k-hull.png", "image/png"),
                "/rankings.js": ("rankings.js", "text/javascript; charset=utf-8"),
                "/rankings.css": ("rankings.css", "text/css; charset=utf-8"),
                "/factory.js": ("factory.js", "text/javascript; charset=utf-8"),
                "/factory.css": ("factory.css", "text/css; charset=utf-8"),
                "/factory-document.css": ("factory-document.css", "text/css; charset=utf-8"),
                "/lists.js": ("lists.js", "text/javascript; charset=utf-8"),
                "/lists.css": ("lists.css", "text/css; charset=utf-8"),
                "/iceberg.js": ("iceberg.js", "text/javascript; charset=utf-8"),
                "/iceberg.css": ("iceberg.css", "text/css; charset=utf-8"),
                "/iceberg-data.json": ("iceberg-data.json", "application/json; charset=utf-8"),
                "/pool.js": ("pool.js", "text/javascript; charset=utf-8"),
                "/pool.css": ("pool.css", "text/css; charset=utf-8"),
                "/regional-qoj-sync.user.js": ("regional-qoj-sync.user.js", "text/javascript; charset=utf-8"),
                "/regionals.js": ("regionals.js", "text/javascript; charset=utf-8"),
                "/regionals.css": ("regionals.css", "text/css; charset=utf-8"),
                "/statement-chengdu-2026-b.png": ("statement-chengdu-2026-b.png", "image/png"),
                "/statement-chengdu-2026-e-polygons.png": ("statement-chengdu-2026-e-polygons.png", "image/png"),
                "/statement-chengdu-2026-e-sample.png": ("statement-chengdu-2026-e-sample.png", "image/png"),
                "/statement-wuhan-2026-a.png": ("statement-wuhan-2026-a.png", "image/png"),
                "/statement-wuhan-2026-e-interaction.png": ("statement-wuhan-2026-e-interaction.png", "image/png"),
                "/statement-wuhan-2026-l-interaction.png": ("statement-wuhan-2026-l-interaction.png", "image/png"),
                "/app.js": ("app.js", "text/javascript; charset=utf-8"),
                "/styles.css": ("styles.css", "text/css; charset=utf-8"),
            }
            target = static_files.get(path)
            if target:
                self._static(handler, target[0], target[1])
                return True
            return False
        except ChallengeError as exc:
            self._json(handler, {"error": exc.code, "message": exc.message}, status=exc.status)
            return True

    def handle_post(self, handler, path: str) -> bool:
        if not self.config.web_enabled or not path.startswith("/api/"):
            return False
        try:
            payload = self._read_json(handler, max_bytes=(8_800_000 if path == "/api/factory/generate" else 1_000_000) if path.startswith("/api/factory/") else (1_000_000 if path == "/api/unfinished/save" else None))
            if path == "/api/regional-qoj/import":
                self._json(handler, self.regionals.qoj.upload(handler.headers.get("Authorization", ""), payload))
                return True
            if path == "/api/auth/register":
                self._register(handler, payload)
                return True
            if path == "/api/auth/login":
                self._login(handler, payload)
                return True

            session = self._require_session(handler)
            self._require_csrf(handler, session)
            if path == "/api/auth/logout":
                self._logout(handler)
                return True

            if path == "/api/factory/export":
                format = payload.get("format")
                data = self.factory.export(payload.get("markdown"), format)
                filename = quote(str(payload.get("title") or "题解")[:120], safe="")
                handler.send_response(200)
                self._security_headers(handler)
                handler.send_header("Content-Type", "application/pdf" if format == "pdf" else "image/png")
                handler.send_header("Content-Disposition", f"attachment; filename=editorial.{format}; filename*=UTF-8''{filename}.{format}")
                handler.send_header("Cache-Control", "no-store")
                handler.send_header("Content-Length", str(len(data)))
                handler.end_headers()
                handler.wfile.write(data)
                return True

            lock = self._user_lock(session["user_id"])
            if not lock.acquire(blocking=False):
                raise ChallengeError("operation_in_progress", "上一个操作还在处理中。", 409)
            try:
                if path == "/api/account/display-name":
                    self._rename(handler, session, payload)
                elif path == "/api/classics/progress":
                    self._json(handler, self.classics.update(session, payload))
                elif path.startswith("/api/factory/"):
                    self._json(handler, self.factory.post(int(session["user_id"]), path.rsplit("/", 1)[-1], payload))
                elif path == "/api/iceberg/link":
                    self._json(handler, self.iceberg.link(session, payload))
                elif path.startswith("/api/lists/"):
                    self._json(handler, self.personal_lists.post(int(session["user_id"]), path.rsplit("/", 1)[-1], payload))
                elif path.startswith("/api/unfinished/"):
                    self._json(handler, self.unfinished.post(session, path.rsplit("/", 1)[-1], payload))
                elif path.startswith("/api/pool/"):
                    self._json(handler, self.pool.post(session, path.rsplit("/", 1)[-1], payload))
                elif path.startswith("/api/regionals/"):
                    self._json(handler, self.regionals.post(session, path.rsplit("/", 1)[-1], payload))
                elif path == "/api/challenges":
                    self._new_challenge(handler, session, payload)
                elif path == "/api/challenges/share":
                    self._share_challenge(handler, session, payload)
                elif path == "/api/challenges/giveup":
                    self._give_up(handler, session)
                elif path == "/api/challenges/hints/reveal":
                    self._reveal_hint(handler, session, payload)
                elif path == "/api/challenges/oral":
                    self._oral_submit(handler, session, payload)
                elif path == "/api/challenges/code":
                    self._code_submit(handler, session, payload)
                elif path == "/api/contest-sessions":
                    self._start_contest_session(handler, session, payload)
                elif path == "/api/contest-sessions/select":
                    self._select_contest_problem(handler, session, payload)
                elif path == "/api/contest-sessions/oral":
                    self._contest_oral_submit(handler, session, payload)
                elif path == "/api/contest-sessions/code":
                    self._contest_code_submit(handler, session, payload)
                elif path == "/api/contest-sessions/end":
                    self._end_contest_session(handler, session)
                else:
                    return False
            finally:
                lock.release()
            return True
        except ChallengeError as exc:
            self._json(handler, {"error": exc.code, "message": exc.message}, status=exc.status)
            return True
        except (TypeError, ValueError, json.JSONDecodeError) as exc:
            self._json(handler, {"error": "invalid_request", "message": str(exc) or "请求格式不正确。"}, status=400)
            return True
        except Exception as exc:
            LOGGER.exception("web request failed path=%s", path)
            safe = redact_sensitive_text(str(exc))
            LOGGER.warning("web request error summary path=%s error=%s", path, safe[:200])
            self._json(handler, {"error": "service_unavailable", "message": "服务暂时不可用，请稍后重试。"}, status=503)
            return True

    def _register(self, handler, payload: dict) -> None:
        if not self.config.web_registration_enabled:
            raise ChallengeError("registration_disabled", "当前已关闭新用户注册。", 403)
        username = str(payload.get("username") or "").strip().lower()
        display_name = _display_name(payload.get("displayName"))
        password = str(payload.get("password") or "")
        if not _USERNAME_RE.fullmatch(username):
            raise ValueError("用户名需为 3-24 位字母、数字、下划线或短横线。")
        _validate_password(password)
        try:
            user = self.service.store.create_web_user(username, display_name, _hash_password(password))
        except ValueError as exc:
            raise ChallengeError("username_taken", "这个用户名已经被使用。", 409) from exc
        self._create_session_response(handler, user, status=201)

    def _rename(self, handler, session: dict, payload: dict) -> None:
        display_name = _display_name(payload.get("displayName"))
        if not self.service.store.update_web_user_display_name(
            int(session["user_id"]), display_name, leaderboard_id=_WEB_LEADERBOARD_ID
        ):
            raise ChallengeError("authentication_required", "请先登录。", 401)
        session = {**session, "display_name": display_name}
        self.rankings.invalidate()
        self._json(handler, {"ok": True, "state": self._state(session)})


    def _login(self, handler, payload: dict) -> None:
        username = str(payload.get("username") or "").strip().lower()
        password = str(payload.get("password") or "")
        user = self.service.store.get_web_user_by_username(username)
        encoded = user["password_hash"] if user is not None else _DUMMY_PASSWORD_HASH
        password_ok = _verify_password(password, encoded)
        if user is None or not password_ok:
            raise ChallengeError("invalid_credentials", "用户名或密码不正确。", 401)
        self._create_session_response(handler, user)

    def _logout(self, handler) -> None:
        token = self._cookie_token(handler)
        if token:
            self.service.store.delete_web_session(_token_hash(token))
        self._json(
            handler,
            {"ok": True},
            extra_headers={"Set-Cookie": self._expired_cookie()},
        )

    def _new_challenge(self, handler, session: dict, payload: dict) -> None:
        _giveup_minutes(payload.get("giveupMinutes"))
        _assistance_settings(payload)
        min_rating = _rating_value(payload.get("minRating"))
        max_rating = _rating_value(payload.get("maxRating"))
        if min_rating > max_rating:
            min_rating, max_rating = max_rating, min_rating
        actor = self._actor(session)
        rating_range = self.service.set_rating_range(actor.scope_id, min_rating, max_rating)
        self.service.issue_problem(actor.scope_id, rating_range)
        active = self.service.get_active_problem(actor.scope_id)
        if active is not None:
            self._set_single_challenge_control(session, active, payload)
        self._json(handler, {"ok": True, "state": self._state(session)})

    def _share_challenge(self, handler, session: dict, payload: dict) -> None:
        _giveup_minutes(payload.get("giveupMinutes"))
        _assistance_settings(payload)
        problem_id = str(payload.get("problemId") or "").strip()
        if len(problem_id) > 200:
            raise ValueError("题号或链接不能超过 200 个字符。")
        parsed = parse_problem_id(problem_id)
        if parsed is None:
            raise ValueError("请输入正确的 Codeforces 题号或题目链接。")
        actor = self._actor(session)
        self.service.issue_specific_problem(actor.scope_id, parsed[0], parsed[1])
        active = self.service.get_active_problem(actor.scope_id)
        if active is not None:
            self._set_single_challenge_control(session, active, payload)
        self._json(handler, {"ok": True, "state": self._state(session)})

    def _give_up(self, handler, session: dict) -> None:
        actor = self._actor(session)
        active = self._expire_single_challenge(session)
        if active is None:
            active = self.service.give_up(actor.scope_id)
            self.service.store.record_web_giveup(actor.leaderboard_id, actor.user_id, active)
        self.pool.record_giveup(session, active.problem.cf_id)
        self.service.store.clear_web_challenge_controls(actor.scope_id)
        self._json(
            handler,
            {"ok": True, "resolved": _revealed_problem(active), "state": self._state(session)},
        )

    def _reveal_hint(self, handler, session: dict, payload: dict) -> None:
        contest_mode = bool(payload.get("contest"))
        actor = self._contest_actor(session) if contest_mode else self._actor(session)
        expired = None if contest_mode else self._expire_single_challenge(session)
        if expired is not None:
            self._json(handler, self._forced_giveup_payload(session, expired))
            return
        active = self.service.get_active_problem(actor.scope_id)
        if active is None:
            raise ChallengeError("no_active_problem", "当前没有可查看提示的题目。", 409)
        if contest_mode:
            self._require_contest_session(int(session["user_id"]))
        control = self._ensure_challenge_control(session, actor.scope_id, active, contest_mode)
        try:
            step = int(payload.get("step"))
        except (TypeError, ValueError) as exc:
            raise ValueError("提示编号不正确。") from exc
        unlock_seconds = _assistance_unlock_seconds(control)
        if step < 0 or step >= len(unlock_seconds):
            raise ValueError("提示编号不正确。")
        elapsed = _elapsed_seconds(control["started_at"], datetime.now(timezone.utc).isoformat()) or 0
        wait_seconds = max(0, unlock_seconds[step] - elapsed)
        if wait_seconds and payload.get("early") is not True:
            raise ChallengeError("hint_locked", f"这条提示还要等待约 {wait_seconds} 秒解锁。", 409)
        if step > 0:
            hints = self.service.solution_bank.hints_for(active.problem, active.statement)
            if len(hints) != 6:
                raise ChallengeError("hint_unavailable", "渐进提示暂时无法生成，请稍后再试。", 503)
        self.service.store.reveal_web_challenge_step(actor.scope_id, active.problem.cf_id, step)
        self._json(handler, {"ok": True, "state": self._state(session)})

    def _oral_submit(self, handler, session: dict, payload: dict) -> None:
        expired = self._expire_single_challenge(session)
        if expired is not None:
            self._json(handler, self._forced_giveup_payload(session, expired))
            return
        submission = str(payload.get("solution") or "").strip()
        if len(submission) > 20_000:
            raise ValueError("做法说明不能超过 20000 个字符。")
        outcome = self.service.submit_solution(self._actor(session), submission)
        self._json(handler, self._outcome_payload(session, outcome))

    def _code_submit(self, handler, session: dict, payload: dict) -> None:
        expired = self._expire_single_challenge(session)
        if expired is not None:
            self._json(handler, self._forced_giveup_payload(session, expired))
            return
        language = str(payload.get("language") or self.config.cf_submit_default_language).strip().lower()
        if language not in _LANGUAGES:
            raise ValueError("当前仅支持 C++、C、Java 和 Python。")
        source = str(payload.get("source") or "")
        if len(source) > 128_000:
            raise ValueError("代码不能超过 128000 个字符。")
        outcome = self.service.submit_code(
            self._actor(session),
            CodeSubmission(language=language, source=source),
        )
        self._json(handler, self._outcome_payload(session, outcome))

    def _start_contest_session(self, handler, session: dict, payload: dict) -> None:
        user_id = int(session["user_id"])
        if self.service.store.get_active_web_contest_session(user_id) is not None:
            raise ChallengeError("active_contest_session", "当前套题还没有结束。", 409)
        category = str(payload.get("category") or "").strip().lower()
        if category not in _CONTEST_CATEGORIES:
            raise ValueError("套题类型必须是 Div. 2、Div. 1 或 Gym。")
        settings = _assistance_settings(payload)
        raw_contest_id = str(payload.get("contestId") or "").strip()
        if raw_contest_id:
            if not raw_contest_id.isdigit() or len(raw_contest_id) > 7:
                raise ValueError("比赛 ID 必须是数字。")
            contest_id = int(raw_contest_id)
            contest, problems = self._fetch_contest(contest_id)
            if contest.phase != "FINISHED":
                raise ValueError("只能用已结束的比赛创建 VP 套题。")
            if not _contest_matches_category(contest.name, contest.is_gym, category):
                raise ValueError("比赛 ID 与所选套题类型不匹配。")
        else:
            contest, problems = self._latest_contest(category)

        first_problem = problems[0]
        try:
            prepared = self.service.prepare_specific_problem(first_problem)
        except ChallengeError:
            raise
        except Exception as exc:
            LOGGER.warning("failed to prepare contest problem %s: %s", first_problem.cf_id, exc)
            raise ChallengeError("problem_unavailable", "这场比赛的题面暂时不可用，请稍后重试。", 503) from exc

        contest_session = self.service.store.create_web_contest_session(user_id, contest, category, problems)
        scope_id = self._contest_scope(user_id)
        try:
            self.service.store.clear_active_problem(scope_id)
            self.service.activate_problem(scope_id, prepared, ranked=False)
            self.service.store.clear_web_challenge_controls(scope_id)
            active = self.service.get_active_problem(scope_id)
            if active is not None:
                self._set_contest_challenge_control(session, scope_id, active, settings)
        except Exception:
            self.service.store.clear_active_problem(scope_id)
            self.service.store.clear_web_challenge_controls(scope_id)
            self.service.store.delete_web_contest_session(contest_session["id"], user_id)
            raise
        self._json(handler, {"ok": True, "state": self._state(session)}, status=201)

    def _select_contest_problem(self, handler, session: dict, payload: dict) -> None:
        user_id = int(session["user_id"])
        contest_session = self._require_contest_session(user_id)
        cf_id = str(payload.get("cfId") or "").strip().upper()
        selected = next((item for item in contest_session["problems"] if item["cf_id"] == cf_id), None)
        if selected is None:
            raise ValueError("这道题不属于当前套题。")
        if cf_id != contest_session["current_cf_id"]:
            try:
                prepared = self.service.prepare_specific_problem(selected["problem"])
            except Exception as exc:
                LOGGER.warning("failed to switch contest problem %s: %s", cf_id, exc)
                raise ChallengeError("problem_unavailable", "这道题的题面暂时不可用，请稍后重试。", 503) from exc
            scope_id = self._contest_scope(user_id)
            self.service.store.clear_active_problem(scope_id)
            self.service.activate_problem(scope_id, prepared, ranked=False)
            contest_session = self.service.store.select_web_contest_problem(contest_session["id"], user_id, cf_id)
            active = self.service.get_active_problem(scope_id)
            if active is not None:
                self._ensure_challenge_control(session, scope_id, active, contest_mode=True)
        self._json(handler, {"ok": True, "state": self._state(session)})

    def _contest_oral_submit(self, handler, session: dict, payload: dict) -> None:
        submission = str(payload.get("solution") or "").strip()
        if len(submission) > 20_000:
            raise ValueError("做法说明不能超过 20000 个字符。")
        user_id = int(session["user_id"])
        contest_session = self._require_contest_session(user_id)
        actor = self._contest_actor(session)
        outcome = self.service.submit_solution(actor, submission, settle=False)
        self.service.store.record_web_contest_attempt(
            contest_session["id"], user_id, outcome.active.problem.cf_id, "oral", outcome.accepted
        )
        response = self._outcome_payload(session, outcome)
        response.pop("resolved", None)
        response["label"] = "ORAL AC" if outcome.accepted else "ORAL REVIEW"
        response["title"] = "口胡通过，继续写代码" if outcome.accepted else "做法还需要修改"
        self._json(handler, response)

    def _contest_code_submit(self, handler, session: dict, payload: dict) -> None:
        language = str(payload.get("language") or self.config.cf_submit_default_language).strip().lower()
        if language not in _LANGUAGES:
            raise ValueError("当前仅支持 C++、C、Java 和 Python。")
        source = str(payload.get("source") or "")
        if len(source) > 128_000:
            raise ValueError("代码不能超过 128000 个字符。")
        user_id = int(session["user_id"])
        contest_session = self._require_contest_session(user_id)
        outcome = self.service.submit_code(
            self._contest_actor(session),
            CodeSubmission(language=language, source=source),
            expected_cf_id=contest_session["current_cf_id"],
            settle=False,
        )
        self.service.store.record_web_contest_attempt(
            contest_session["id"], user_id, outcome.active.problem.cf_id, "code", outcome.accepted
        )
        response = self._outcome_payload(session, outcome)
        response.pop("resolved", None)
        response["label"] = "CODE AC" if outcome.accepted else response.get("label", "CODE REVIEW")
        response["title"] = "代码通过" if outcome.accepted else response.get("title", "代码还未通过")
        self._json(handler, response)

    def _end_contest_session(self, handler, session: dict) -> None:
        user_id = int(session["user_id"])
        contest_session = self._require_contest_session(user_id)
        ended = self.service.store.end_web_contest_session(contest_session["id"], user_id)
        scope_id = self._contest_scope(user_id)
        self.service.store.clear_active_problem(scope_id)
        self.service.store.clear_web_challenge_controls(scope_id)
        self._json(
            handler,
            {
                "ok": True,
                "ended": _contest_session_json(ended, None),
                "state": self._state(session),
            },
        )

    def _fetch_contest(self, contest_id: int):
        try:
            return self.service.cf.fetch_contest(contest_id)
        except Exception as exc:
            LOGGER.warning("failed to load Codeforces contest %s: %s", contest_id, exc)
            raise ChallengeError("contest_unavailable", "没有找到可访问的比赛套题，请检查比赛 ID。", 404) from exc

    def _latest_contest(self, category: str):
        try:
            contests = self.service.cf.fetch_contests(gym=category == "gym")
        except Exception as exc:
            LOGGER.warning("failed to load Codeforces contest list: %s", exc)
            raise ChallengeError("contest_list_unavailable", "Codeforces 比赛列表暂时不可用。", 503) from exc
        candidates = [
            contest
            for contest in contests
            if contest.phase == "FINISHED" and _contest_matches_category(contest.name, contest.is_gym, category)
        ]
        for candidate in candidates[:20]:
            try:
                return self.service.cf.fetch_contest(candidate.contest_id)
            except Exception as exc:
                LOGGER.info("skip unavailable contest %s: %s", candidate.contest_id, exc)
        raise ChallengeError("contest_unavailable", "暂时没有找到可访问的该类型比赛。", 503)

    def _require_contest_session(self, user_id: int) -> dict:
        contest_session = self.service.store.get_active_web_contest_session(user_id)
        if contest_session is None:
            raise ChallengeError("no_contest_session", "当前没有进行中的套题。", 409)
        return contest_session

    def _outcome_payload(self, session: dict, outcome: SubmissionOutcome) -> dict:
        payload: dict = {
            "ok": True,
            "accepted": outcome.accepted,
            "message": outcome.reason,
            "state": self._state(session),
        }
        if outcome.accepted:
            payload["resolved"] = _revealed_problem(outcome.active)
            if outcome.settled:
                self.service.store.clear_web_challenge_controls(self._actor(session).scope_id)
        if outcome.stat is not None:
            payload["rating"] = round(outcome.leaderboard_rating or outcome.stat.rating, 2)
            payload["solvedCount"] = outcome.stat.solved_count
        if outcome.remote_result is not None:
            result = outcome.remote_result
            if result.verdict.startswith("LLM_"):
                payload["label"] = "LLM FALLBACK"
                payload["title"] = "静态审核通过" if result.accepted else "静态审核未通过"
            payload["verdict"] = {
                "code": result.verdict,
                "message": result.message,
                "submissionId": result.submission_id,
                "passedTests": result.passed_tests,
                "timeMs": result.time_ms,
                "memoryKb": result.memory_bytes // 1024 if result.memory_bytes is not None else None,
                "url": result.url if outcome.accepted else "",
            }
        return payload

    def _state(self, session: dict) -> dict:
        actor = self._actor(session)
        forced_giveup = self._expire_single_challenge(session)
        active = self.service.get_active_problem(actor.scope_id)
        rating_range = self.service.get_rating_range(actor.scope_id)
        stat = self.service.get_user_stat(actor)
        contest_session = self.service.store.get_active_web_contest_session(int(session["user_id"]))
        contest_active = (
            self.service.get_active_problem(self._contest_scope(int(session["user_id"])))
            if contest_session is not None
            else None
        )
        last_contest_session = (
            None
            if contest_session is not None
            else self.service.store.get_latest_ended_web_contest_session(int(session["user_id"]))
        )
        contest_json = _contest_session_json(contest_session, contest_active) if contest_session else None
        if active is not None:
            active_json = _active_json(active, self.service.giveup_wait_seconds(active))
            active_json["assistance"] = self._assistance_json(session, actor.scope_id, active, contest_mode=False)
        else:
            active_json = None
            if forced_giveup is None:
                self.service.store.clear_web_challenge_controls(actor.scope_id)
        if contest_json and contest_active is not None and contest_json.get("active"):
            contest_json["active"]["assistance"] = self._assistance_json(
                session,
                self._contest_scope(int(session["user_id"])),
                contest_active,
                contest_mode=True,
            )
        return {
            "authenticated": True,
            "csrfToken": session["csrf_token"],
            "user": {
                "id": session["user_id"],
                "username": session["username"],
                "displayName": session["display_name"],
            },
            "ratingRange": {"min": rating_range.min_rating, "max": rating_range.max_rating},
            "me": _stat_json(stat),
            "active": active_json,
            "contestSession": contest_json,
            "lastContestSession": _contest_session_json(last_contest_session, None) if last_contest_session else None,
            "forcedGiveup": _revealed_problem(forced_giveup) if forced_giveup else None,
            "leaderboard": self._leaderboard(),
            "capabilities": {
                "oralJudge": self.service.judge.configured,
                "codeJudge": self.service.code_judge_available,
                "codeJudgeStatus": self.service.code_judge_availability,
                "registration": self.config.web_registration_enabled,
            },
        }

    def _set_single_challenge_control(self, session: dict, active: ActiveProblem, payload: dict) -> dict:
        minutes = _giveup_minutes(payload.get("giveupMinutes"))
        settings = _assistance_settings(payload)
        started_at = active.created_at
        start = _parse_datetime(started_at) or datetime.now(timezone.utc)
        giveup_at = (start + timedelta(minutes=minutes)).isoformat()
        return self.service.store.set_web_challenge_control(
            self._actor(session).scope_id,
            int(session["user_id"]),
            active.problem.cf_id,
            started_at,
            giveup_at=giveup_at,
            giveup_minutes=minutes,
            **settings,
            reset=True,
        )

    def _set_contest_challenge_control(
        self,
        session: dict,
        scope_id: int,
        active: ActiveProblem,
        settings: dict,
    ) -> dict:
        contest = self.service.store.get_active_web_contest_session(int(session["user_id"]))
        selected = (
            next((item for item in contest["problems"] if item["cf_id"] == active.problem.cf_id), None)
            if contest is not None
            else None
        )
        started_at = selected["opened_at"] if selected and selected["opened_at"] else active.created_at
        return self.service.store.set_web_challenge_control(
            scope_id,
            int(session["user_id"]),
            active.problem.cf_id,
            started_at,
            **settings,
            reset=False,
        )

    def _forced_giveup_payload(self, session: dict, active: ActiveProblem) -> dict:
        resolved = _revealed_problem(active)
        current_state = self._state(session)
        current_state["forcedGiveup"] = resolved
        return {
            "ok": True,
            "accepted": False,
            "label": "TIME LIMIT REACHED",
            "title": "已按约定强制放弃",
            "message": "你设置的自愿时限已到，本轮自动结束。",
            "resolved": resolved,
            "state": current_state,
        }

    def _ensure_challenge_control(
        self,
        session: dict,
        scope_id: int,
        active: ActiveProblem,
        contest_mode: bool,
    ) -> dict:
        control = self.service.store.get_web_challenge_control(scope_id, active.problem.cf_id)
        if control is not None:
            return _resolved_hint_control(control, active.problem.rating)
        started_at = active.created_at
        if contest_mode:
            contest = self.service.store.get_active_web_contest_session(int(session["user_id"]))
            if contest is not None:
                selected = next(
                    (item for item in contest["problems"] if item["cf_id"] == active.problem.cf_id),
                    None,
                )
                if selected and selected["opened_at"]:
                    started_at = selected["opened_at"]
        settings = self.service.store.get_web_challenge_settings(scope_id) or _assistance_settings({})
        control = self.service.store.set_web_challenge_control(
            scope_id,
            int(session["user_id"]),
            active.problem.cf_id,
            started_at,
            **settings,
            reset=False,
        )
        return _resolved_hint_control(control, active.problem.rating)

    def _assistance_json(
        self,
        session: dict,
        scope_id: int,
        active: ActiveProblem,
        contest_mode: bool,
    ) -> dict:
        control = self._ensure_challenge_control(session, scope_id, active, contest_mode)
        now = datetime.now(timezone.utc).isoformat()
        elapsed = _elapsed_seconds(control["started_at"], now) or 0
        revealed = set(control["revealed_steps"])
        cached_hints = _compressed_hints(
            self.service.store.get_problem_hints(active.problem.cf_id), control["hint_count"]
        )
        steps = []
        for step, unlock_seconds in enumerate(_assistance_unlock_seconds(control)):
            item = {
                "step": step,
                "label": "算法标签" if step == 0 else f"Hint {step}",
                "unlockSeconds": unlock_seconds,
                "waitSeconds": max(0, unlock_seconds - elapsed),
                "revealed": step in revealed,
            }
            if step == 0 and step in revealed:
                item["tags"] = list(active.problem.tags)
            elif step in revealed and len(cached_hints) == control["hint_count"]:
                item["content"] = cached_hints[step - 1]
            steps.append(item)
        return {
            "startedAt": control["started_at"],
            "giveupAt": control["giveup_at"] or None,
            "giveupMinutes": control["giveup_minutes"] or None,
            "tagUnlockMinutes": control["tag_unlock_minutes"],
            "firstHintMinutes": control["first_hint_minutes"],
            "hintIntervalMinutes": control["hint_interval_minutes"],
            "hintCount": control["hint_count"],
            "steps": steps,
        }

    def _expire_single_challenge(self, session: dict) -> Optional[ActiveProblem]:
        actor = self._actor(session)
        active = self.service.get_active_problem(actor.scope_id)
        if active is None:
            return None
        control = self.service.store.get_web_challenge_control(actor.scope_id, active.problem.cf_id)
        if control is None or not control["giveup_at"]:
            return None
        deadline = _parse_datetime(control["giveup_at"])
        if deadline is None or datetime.now(timezone.utc) < deadline:
            return None
        self.service.store.record_web_giveup(actor.leaderboard_id, actor.user_id, active, automatic=True)
        self.pool.record_giveup(session, active.problem.cf_id)
        self.service.store.clear_active_problem(actor.scope_id)
        self.service.store.clear_web_challenge_controls(actor.scope_id)
        return active

    def _leaderboard(self) -> list:
        return [
            {**_stat_json(stat), "rank": index}
            for index, stat in enumerate(self.service.list_leaderboard(_WEB_LEADERBOARD_ID)[:50], start=1)
        ]

    def _ac_records(self, session: dict) -> dict:
        history = self.service.store.list_user_accepted_problems(
            _WEB_LEADERBOARD_ID,
            int(session["user_id"]),
        )
        rating_counts = Counter(item["rating"] for item in history)
        return {
            "practiceHistory": self.service.store.list_user_practice_history(_WEB_LEADERBOARD_ID, int(session["user_id"])),
            "total": len(history),
            "ratingBreakdown": [
                {"rating": rating, "count": count}
                for rating, count in sorted(rating_counts.items(), reverse=True)
            ],
            "history": [
                {
                    "cfId": item["cf_id"],
                    "title": item["title"],
                    "rating": item["rating"] or None,
                    "acceptedAt": item["accepted_at"],
                    "method": item["method"],
                    "verdict": item["verdict"],
                    "submissionUrl": item["submission_url"],
                    "codeforcesUrl": item["codeforces_url"],
                    "solutionUrl": item["solution_url"],
                }
                for item in history
            ],
        }

    def _actor(self, session: dict) -> ChallengeActor:
        user_id = int(session["user_id"])
        return ChallengeActor(
            scope_id=-(_WEB_SCOPE_OFFSET + user_id),
            leaderboard_id=_WEB_LEADERBOARD_ID,
            user_id=user_id,
            display_name=str(session["display_name"]),
        )

    def _contest_actor(self, session: dict) -> ChallengeActor:
        user_id = int(session["user_id"])
        return ChallengeActor(
            scope_id=self._contest_scope(user_id),
            leaderboard_id=_WEB_LEADERBOARD_ID,
            user_id=user_id,
            display_name=str(session["display_name"]),
        )

    @staticmethod
    def _contest_scope(user_id: int) -> int:
        return -(_WEB_CONTEST_SCOPE_OFFSET + user_id)

    def _create_session_response(self, handler, user: dict, status: int = 200) -> None:
        token = secrets.token_urlsafe(32)
        csrf_token = secrets.token_urlsafe(24)
        expires = datetime.now(timezone.utc) + timedelta(hours=max(1, self.config.web_session_hours))
        self.service.store.create_web_session(_token_hash(token), int(user["id"]), csrf_token, expires.isoformat())
        session = {
            "user_id": int(user["id"]),
            "username": str(user["username"]),
            "display_name": str(user["display_name"]),
            "csrf_token": csrf_token,
        }
        self._json(
            handler,
            {"ok": True, "state": self._state(session)},
            status=status,
            extra_headers={"Set-Cookie": self._session_cookie(token)},
        )

    def _require_session(self, handler) -> dict:
        token = self._cookie_token(handler)
        session = self.service.store.get_web_session(_token_hash(token)) if token else None
        if session is None:
            raise ChallengeError("authentication_required", "请先登录。", 401)
        return session

    def _require_csrf(self, handler, session: dict) -> None:
        supplied = str(handler.headers.get("X-CSRF-Token") or "")
        if not supplied or not hmac.compare_digest(supplied, session["csrf_token"]):
            raise ChallengeError("invalid_csrf", "页面会话已失效，请刷新后重试。", 403)

    def _cookie_token(self, handler) -> str:
        cookie = SimpleCookie()
        try:
            cookie.load(handler.headers.get("Cookie") or "")
        except Exception:
            return ""
        morsel = cookie.get(_SESSION_COOKIE)
        return morsel.value if morsel else ""

    def _read_json(self, handler, max_bytes=None) -> dict:
        raw_length = handler.headers.get("Content-Length") or "0"
        try:
            length = int(raw_length)
        except ValueError as exc:
            raise ValueError("无效的请求长度。") from exc
        if length < 0 or length > (max_bytes or self.config.web_max_body_bytes):
            raise ChallengeError("request_too_large", "请求内容过大。", 413)
        if length == 0:
            return {}
        payload = json.loads(handler.rfile.read(length).decode("utf-8"))
        if not isinstance(payload, dict):
            raise ValueError("请求内容必须是 JSON 对象。")
        return payload

    def _user_lock(self, user_id: int) -> threading.Lock:
        with self._locks_guard:
            return self._locks.setdefault(user_id, threading.Lock())

    def _session_cookie(self, token: str) -> str:
        parts = [
            f"{_SESSION_COOKIE}={token}",
            "Path=/",
            "HttpOnly",
            "SameSite=Lax",
            f"Max-Age={max(1, self.config.web_session_hours) * 3600}",
        ]
        if self.config.web_cookie_secure:
            parts.append("Secure")
        return "; ".join(parts)

    def _expired_cookie(self) -> str:
        parts = [f"{_SESSION_COOKIE}=", "Path=/", "HttpOnly", "SameSite=Lax", "Max-Age=0"]
        if self.config.web_cookie_secure:
            parts.append("Secure")
        return "; ".join(parts)

    def _static(self, handler, filename: str, content_type: str, no_cache: bool = False) -> None:
        data = (self.static_dir / filename).read_bytes()
        handler.send_response(200)
        self._security_headers(handler)
        handler.send_header("Content-Type", content_type)
        handler.send_header("Cache-Control", "no-store" if no_cache else "public, max-age=300")
        handler.send_header("Content-Length", str(len(data)))
        handler.end_headers()
        handler.wfile.write(data)

    def _json(self, handler, payload: dict, status: int = 200, extra_headers: Optional[dict] = None) -> None:
        data = json.dumps(payload, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
        handler.send_response(status)
        self._security_headers(handler)
        handler.send_header("Content-Type", "application/json; charset=utf-8")
        handler.send_header("Cache-Control", "no-store")
        for name, value in (extra_headers or {}).items():
            handler.send_header(name, value)
        handler.send_header("Content-Length", str(len(data)))
        handler.end_headers()
        handler.wfile.write(data)

    @staticmethod
    def _security_headers(handler) -> None:
        handler.send_header("X-Content-Type-Options", "nosniff")
        handler.send_header("X-Frame-Options", "DENY")
        handler.send_header("Referrer-Policy", "strict-origin-when-cross-origin")
        page = urlsplit(getattr(handler, "path", "")).path.rstrip("/")
        if page in {"/factory", "/regionals"}:
            images = "'self' data: blob:" if page == "/factory" else "'self' https: http:"
            handler.send_header("Content-Security-Policy", f"default-src 'self'; img-src {images}; style-src 'self' 'unsafe-inline'; script-src 'self'; font-src 'self'; connect-src 'self'; base-uri 'none'; frame-ancestors 'none'; form-action 'self'")
            return
        handler.send_header(
            "Content-Security-Policy",
            "default-src 'self'; img-src 'self' https: http:; style-src 'self'; "
            "script-src 'self'; connect-src 'self'; base-uri 'none'; frame-ancestors 'none'; form-action 'self'",
        )


def _rating_value(value: Any) -> int:
    if isinstance(value, bool):
        raise ValueError("难度必须是整数。")
    try:
        rating = int(value)
    except (TypeError, ValueError) as exc:
        raise ValueError("难度必须是整数。") from exc
    if rating < 800 or rating > 4000 or rating % 100:
        raise ValueError("难度需为 800-4000 之间的整百数。")
    return rating


def _giveup_minutes(value: Any) -> int:
    if value in (None, ""):
        return _DEFAULT_GIVEUP_MINUTES
    if isinstance(value, bool):
        raise ValueError("强制放弃时长必须是整数分钟。")
    try:
        minutes = int(value)
    except (TypeError, ValueError) as exc:
        raise ValueError("强制放弃时长必须是整数分钟。") from exc
    if minutes < _MIN_GIVEUP_MINUTES or minutes > _MAX_GIVEUP_MINUTES:
        raise ValueError(
            f"强制放弃时长需在 {_MIN_GIVEUP_MINUTES}-{_MAX_GIVEUP_MINUTES} 分钟之间。"
        )
    return minutes


def _assistance_settings(payload: dict) -> dict:
    return {
        "tag_unlock_minutes": _bounded_int(
            payload.get("tagUnlockMinutes"),
            _DEFAULT_TAG_UNLOCK_MINUTES,
            0,
            _MAX_ASSISTANCE_MINUTES,
            "算法标签解锁时间",
        ),
        "first_hint_minutes": _bounded_int(
            payload.get("firstHintMinutes"),
            _DEFAULT_FIRST_HINT_MINUTES,
            0,
            _MAX_ASSISTANCE_MINUTES,
            "首条提示解锁时间",
        ),
        "hint_interval_minutes": _bounded_int(
            payload.get("hintIntervalMinutes"),
            _DEFAULT_HINT_INTERVAL_MINUTES,
            0,
            _MAX_HINT_INTERVAL_MINUTES,
            "提示间隔",
        ),
        "hint_count": _bounded_int(
            payload.get("hintCount"),
            _DEFAULT_HINT_COUNT,
            0,
            _MAX_HINT_COUNT,
            "提示数量",
        ),
    }


def _bounded_int(value: Any, default: int, minimum: int, maximum: int, label: str) -> int:
    if value in (None, ""):
        return default
    if isinstance(value, bool):
        raise ValueError(f"{label}必须是整数。")
    try:
        parsed = int(value)
    except (TypeError, ValueError) as exc:
        raise ValueError(f"{label}必须是整数。") from exc
    if parsed < minimum or parsed > maximum:
        raise ValueError(f"{label}需在 {minimum}-{maximum} 之间。")
    return parsed


def _resolved_hint_control(control: dict, rating: int) -> dict:
    if control["hint_count"]:
        return control
    count = 2 if rating <= 1200 else 3 if rating <= 1800 else 4 if rating <= 2400 else 5
    return {**control, "hint_count": count}


def _compressed_hints(hints: tuple[str, ...], count: int) -> tuple[str, ...]:
    if len(hints) != 6:
        return ()
    # Keep every stage, including the final implementation advice.
    return tuple(
        "\n".join(hints[index * 6 // count:(index + 1) * 6 // count])
        for index in range(count)
    )


def _assistance_unlock_seconds(control: dict) -> tuple[int, ...]:
    hint_count = max(1, min(_MAX_HINT_COUNT, int(control["hint_count"])))
    first_hint = max(0, int(control["first_hint_minutes"]))
    interval = max(0, int(control["hint_interval_minutes"]))
    return (
        max(0, int(control["tag_unlock_minutes"])) * 60,
        *((first_hint + index * interval) * 60 for index in range(hint_count)),
    )


def _display_name(value: Any) -> str:
    if not isinstance(value, str):
        raise ValueError("显示名需为 1-32 个可见字符。")
    name = value.strip()
    if not name or len(name) > 32 or any(ord(char) < 32 or 127 <= ord(char) <= 159 for char in name):
        raise ValueError("显示名需为 1-32 个可见字符。")
    return name



def _validate_password(password: str) -> None:
    if len(password) < 8 or len(password) > 128:
        raise ValueError("密码长度需为 8-128 个字符。")


def _hash_password(password: str) -> str:
    iterations = 310_000
    salt = secrets.token_bytes(16)
    digest = hashlib.pbkdf2_hmac("sha256", password.encode("utf-8"), salt, iterations)
    return f"pbkdf2_sha256${iterations}${salt.hex()}${digest.hex()}"


def _verify_password(password: str, encoded: str) -> bool:
    try:
        algorithm, raw_iterations, raw_salt, raw_digest = encoded.split("$", 3)
        if algorithm != "pbkdf2_sha256":
            return False
        digest = hashlib.pbkdf2_hmac(
            "sha256",
            password.encode("utf-8"),
            bytes.fromhex(raw_salt),
            int(raw_iterations),
        )
        return hmac.compare_digest(digest, bytes.fromhex(raw_digest))
    except (TypeError, ValueError):
        return False


def _token_hash(token: str) -> str:
    return hashlib.sha256(token.encode("utf-8")).hexdigest()


def _stat_json(stat: UserStat) -> dict:
    return {
        "userId": stat.user_id,
        "displayName": stat.display_name,
        "solvedCount": stat.solved_count,
        "rating": round(leaderboard_rating(stat.solved_ratings, stat.rating), 2),
        "highestSolved": stat.solved_ratings[0] if stat.solved_ratings else None,
    }


def _active_json(active: ActiveProblem, giveup_wait: int) -> dict:
    statement = active.statement
    return {
        "createdAt": active.created_at,
        "giveupWaitSeconds": giveup_wait,
        "ranked": active.ranked,
        "statement": {
            "description": _safe_statement_html(statement.description, statement.source_url),
            "input": _safe_statement_html(statement.input_format, statement.source_url),
            "output": _safe_statement_html(statement.output_format, statement.source_url),
            "hint": _safe_statement_html(statement.hint, statement.source_url),
            "samples": [{"input": sample[0], "output": sample[1]} for sample in statement.samples],
        },
    }


def _revealed_problem(active: ActiveProblem) -> dict:
    problem = active.problem
    return {
        "cfId": problem.cf_id,
        "title": active.statement.title or problem.name,
        "rating": problem.rating or None,
        "tags": list(problem.tags),
        "codeforcesUrl": problem.cf_url,
        "luoguUrl": problem.luogu_url,
        "solutionUrl": problem.luogu_solution_url,
        "ranked": active.ranked,
    }


def _contest_matches_category(name: str, is_gym: bool, category: str) -> bool:
    if category == "gym":
        return is_gym
    if is_gym:
        return False
    division = "1" if category == "div1" else "2"
    return re.search(rf"\bDiv(?:ision)?\.?\s*{division}\b", name, re.IGNORECASE) is not None


def _contest_session_json(contest_session: dict, active: Optional[ActiveProblem]) -> dict:
    started_at = contest_session["started_at"]
    clock_end = contest_session["ended_at"] or datetime.now(timezone.utc).isoformat()
    is_gym = contest_session["category"] == "gym"
    problems = []
    for item in contest_session["problems"]:
        problem = item["problem"]
        opened_at = item["opened_at"]
        oral_at = item["oral_accepted_at"]
        code_at = item["code_accepted_at"]
        thinking_seconds = item["thinking_seconds"]
        coding_seconds = item["coding_seconds"]
        if contest_session["status"] == "active" and problem.cf_id == contest_session["current_cf_id"]:
            current_elapsed = _elapsed_seconds(contest_session["current_selected_at"], clock_end) or 0
            if not oral_at and not code_at:
                thinking_seconds += current_elapsed
            elif oral_at and not code_at:
                coding_seconds += current_elapsed
        base_url = "gym" if is_gym else "contest"
        problems.append(
            {
                "cfId": problem.cf_id,
                "index": problem.index,
                "title": problem.name,
                "rating": problem.rating or None,
                "tags": list(problem.tags) if contest_session["status"] == "ended" else [],
                "url": f"https://codeforces.com/{base_url}/{problem.contest_id}/problem/{problem.index}",
                "current": problem.cf_id == contest_session["current_cf_id"],
                "openedAt": opened_at or None,
                "oralAcceptedAt": oral_at or None,
                "codeAcceptedAt": code_at or None,
                "openedSeconds": _elapsed_seconds(started_at, opened_at),
                "oralAcSeconds": _elapsed_seconds(started_at, oral_at),
                "codeAcSeconds": _elapsed_seconds(started_at, code_at),
                "thinkingSeconds": thinking_seconds if opened_at else None,
                "codingSeconds": coding_seconds if oral_at else None,
                "splitAvailable": bool(oral_at),
                "oralAttempts": item["oral_attempts"],
                "codeAttempts": item["code_attempts"],
            }
        )

    active_json = None
    if active is not None:
        active_json = _active_json(active, 0)
        current = next((item for item in problems if item["cfId"] == active.problem.cf_id), None)
        active_json["problem"] = current
    return {
        "id": contest_session["id"],
        "contestId": contest_session["contest_id"],
        "contestName": contest_session["contest_name"],
        "category": contest_session["category"],
        "durationSeconds": contest_session["duration_seconds"],
        "startedAt": started_at,
        "endedAt": contest_session["ended_at"] or None,
        "status": contest_session["status"],
        "elapsedSeconds": _elapsed_seconds(started_at, clock_end) or 0,
        "currentCfId": contest_session["current_cf_id"],
        "problems": problems,
        "active": active_json,
    }


def _elapsed_seconds(start_value: str, end_value: str) -> Optional[int]:
    if not start_value or not end_value:
        return None
    try:
        start = datetime.fromisoformat(start_value.replace("Z", "+00:00"))
        end = datetime.fromisoformat(end_value.replace("Z", "+00:00"))
    except (TypeError, ValueError):
        return None
    if start.tzinfo is None:
        start = start.replace(tzinfo=timezone.utc)
    if end.tzinfo is None:
        end = end.replace(tzinfo=timezone.utc)
    return max(0, int((end - start).total_seconds()))


def _parse_datetime(value: str) -> Optional[datetime]:
    if not value:
        return None
    try:
        parsed = datetime.fromisoformat(value.replace("Z", "+00:00"))
    except (TypeError, ValueError):
        return None
    return parsed.replace(tzinfo=timezone.utc) if parsed.tzinfo is None else parsed


def _safe_statement_html(value: str, source_url: str) -> str:
    if not value.strip():
        return ""
    try:
        rendered = _markdown_to_html(value, source_url)
    except RuntimeError as exc:
        if "markdown is required" not in str(exc):
            raise
        rendered = value
    sanitizer = _HTMLSanitizer()
    sanitizer.feed(rendered)
    sanitizer.close()
    return sanitizer.result


class _HTMLSanitizer(HTMLParser):
    allowed_tags = {
        "a", "b", "blockquote", "br", "code", "div", "em", "i", "img", "li", "ol", "p",
        "pre", "span", "strong", "sub", "sup", "table", "tbody", "td", "th", "thead", "tr", "ul",
    }
    void_tags = {"br", "img"}
    suppressed_tags = {"script", "style", "iframe", "object", "embed", "form", "input", "button"}

    def __init__(self) -> None:
        super().__init__(convert_charrefs=True)
        self.parts: list[str] = []
        self.suppressed_depth = 0

    @property
    def result(self) -> str:
        return "".join(self.parts)

    def handle_starttag(self, tag: str, attrs) -> None:
        tag = tag.lower()
        if tag in self.suppressed_tags:
            self.suppressed_depth += 1
            return
        if self.suppressed_depth or tag not in self.allowed_tags:
            return
        clean_attrs = []
        for name, value in attrs:
            name = name.lower()
            value = value or ""
            if tag == "a" and name == "href" and _safe_url(value):
                clean_attrs.append(("href", value))
                clean_attrs.extend((("target", "_blank"), ("rel", "noopener noreferrer")))
            elif tag == "img" and name in {"src", "alt"}:
                if name == "alt" or _safe_url(value):
                    clean_attrs.append((name, value))
            elif tag == "span" and name == "class":
                classes = " ".join(part for part in value.split() if part in {"math", "math-display"})
                if classes:
                    clean_attrs.append(("class", classes))
            elif tag in {"td", "th"} and name in {"colspan", "rowspan"} and value.isdigit():
                clean_attrs.append((name, value))
        attributes = "".join(f' {name}="{html.escape(value, quote=True)}"' for name, value in clean_attrs)
        self.parts.append(f"<{tag}{attributes}>")

    def handle_endtag(self, tag: str) -> None:
        tag = tag.lower()
        if tag in self.suppressed_tags:
            self.suppressed_depth = max(0, self.suppressed_depth - 1)
            return
        if not self.suppressed_depth and tag in self.allowed_tags and tag not in self.void_tags:
            self.parts.append(f"</{tag}>")

    def handle_data(self, data: str) -> None:
        if not self.suppressed_depth:
            self.parts.append(html.escape(data))


def _safe_url(value: str) -> bool:
    return bool(re.fullmatch(r"/statement-[A-Za-z0-9_.-]+\.(?:png|jpe?g|pdf)", value)) or urlsplit(value).scheme.lower() in {"http", "https"}
