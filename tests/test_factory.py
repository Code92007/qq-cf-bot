import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from qq_cf_bot.config import Config
from qq_cf_bot.core import ChallengeError, ChallengeService
from qq_cf_bot.factory import EditorialFactory, image_urls, render_markdown
from qq_cf_bot.llm import ImagePrompt, _payload
from qq_cf_bot.webapp import WebApplication
from test_webapp import _Handler


class FactoryTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        with patch.dict("os.environ", {"BOT_DATA_DIR": self.temp.name, "JUDGE_ENABLED": "false", "CF_SUBMIT_ENABLED": "false", "WEB_COOKIE_SECURE": "false"}, clear=True):
            config = Config.from_env()
        self.web = WebApplication(config, ChallengeService(config))
        self.factory = self.web.factory
        self.user = self.web.service.store.create_web_user("alice", "Alice", "unused")["id"]
        self.other = self.web.service.store.create_web_user("bob", "Bob", "unused")["id"]
        self.factory.client = Mock(configured=True, complete_json=Mock(return_value=json.dumps({"title": "测试题解", "markdown": "# 题解\n\n关键观察：$a_i < b_i$。"})))

    def tearDown(self):
        self.temp.cleanup()

    def profile(self):
        return self.factory.post(self.user, "save-profile", {"name": "我的风格", "editorials": "样本甲\n---\n样本乙", "codes": "int main() {}", "skill": "先观察，再推导。"})

    def run_job(self, kind, payload):
        with patch("qq_cf_bot.factory.threading.Thread") as thread:
            job = self.factory.start(self.user, kind, payload)
        self.factory.run(*thread.call_args.kwargs["args"])
        return self.factory.get(self.user, "job", job["id"])

    def test_api_requires_session_and_csrf(self):
        handler = _Handler()
        self.web.handle_get(handler, "/api/factory")
        self.assertEqual(handler.status, 401)
        register = _Handler({"username": "carol", "displayName": "Carol", "password": "password123"})
        self.web.handle_post(register, "/api/auth/register")
        cookie = register.header("Set-Cookie").split(";", 1)[0]
        denied = _Handler({"markdown": "hello"}, cookie=cookie)
        self.web.handle_post(denied, "/api/factory/preview")
        self.assertEqual(denied.status, 403)

    def test_profiles_persist_and_enforce_owner_and_version(self):
        profile = self.profile()
        self.assertEqual(self.factory.state(self.user)["profiles"][0]["editorials"], "样本甲\n---\n样本乙")
        with self.assertRaises(ChallengeError):
            self.factory.post(self.other, "save-profile", {**profile, "name": "stolen"})
        with self.assertRaises(ChallengeError):
            self.factory.post(self.user, "save-profile", {**profile, "version": 0})
        updated = self.factory.post(self.user, "save-profile", {**profile, "name": "更新"})
        self.assertEqual(updated["version"], 2)

    def test_generation_is_durable_and_history_is_private(self):
        job = self.run_job("generate", {"statement": "完整题面", "reference": "参考代码", "skill": "我的规则"})
        self.assertEqual(job["status"], "succeeded")
        document = self.factory.get(self.user, "document", job["document_id"])
        self.assertEqual(document["skill"], "我的规则")
        self.assertEqual(document["statement"], "完整题面")
        self.assertEqual(self.factory.state(self.other)["documents"], [])
        for action, record in [("document", document["id"]), ("job", job["id"])]:
            with self.assertRaises(ChallengeError):
                self.factory.get(self.other, action, record)
        document["markdown"] += "\n手动修改"
        saved = self.factory.post(self.user, "save-document", document)
        self.assertEqual(saved["version"], 2)
        with self.assertRaises(ChallengeError):
            self.factory.post(self.user, "save-document", document)
        restarted = EditorialFactory(self.web)
        self.assertIn("手动修改", restarted.get(self.user, "document", document["id"])["markdown"])

    def test_extraction_does_not_overwrite_newer_manual_edits(self):
        profile = self.profile()
        with patch("qq_cf_bot.factory.threading.Thread") as thread:
            job = self.factory.start(self.user, "extract", profile)
        self.factory.post(self.user, "save-profile", {**profile, "skill": "更新的人工规则"})
        self.factory.run(*thread.call_args.kwargs["args"])
        self.assertEqual(self.factory.state(self.user)["profiles"][0]["skill"], "更新的人工规则")
        self.assertIn("关键观察", self.factory.get(self.user, "job", job["id"])["result"])

    def test_busy_jobs_and_restart_are_explicit(self):
        profile = self.profile()
        with patch("qq_cf_bot.factory.threading.Thread"):
            job = self.factory.start(self.user, "extract", profile)
            with self.assertRaises(ChallengeError):
                self.factory.start(self.user, "extract", profile)
        restarted = EditorialFactory(self.web)
        self.assertEqual(restarted.get(self.user, "job", job["id"])["status"], "failed")

    def test_generation_failure_does_not_expose_provider_credentials(self):
        self.factory.client.complete_json.side_effect = RuntimeError("Authorization: Bearer secret-token")
        with patch("qq_cf_bot.factory.LOGGER"):
            job = self.run_job("generate", {"statement": "题目", "skill": "规则"})
        self.assertEqual(job["status"], "failed")
        self.assertNotIn("secret-token", json.dumps(job))
        self.assertEqual(self.factory.state(self.user)["documents"], [])

    def test_markdown_preserves_math_headings_and_code_but_removes_active_html(self):
        rendered = render_markdown('# 标题\n\n公式 $a_i < b_i$ 与 $$\\sum_{i=1}^n i$$。\n\n```cpp\n#include <bits/stdc++.h>\n```\n\n<script>bad()</script><img src="http://127.0.0.1/private"><a href="javascript:bad()" onclick="bad()">link</a>')
        self.assertIn("<h1>标题</h1>", rendered)
        self.assertIn("a_i &lt; b_i", rendered)
        self.assertIn("\\sum_{i=1}^n", rendered)
        self.assertIn("&lt;bits/stdc++.h&gt;", rendered)
        for value in ("<script", "<img", "javascript:", "onclick", "bad()"):
            self.assertNotIn(value, rendered)

    def test_image_inputs_use_all_supported_wire_formats(self):
        image = "data:image/png;base64,iVBORw0KGgo="
        prompt = ImagePrompt("看图解题", image_urls([image]))
        for wire in ("chat_completions", "responses", "responses_stream", "responses_websocket"):
            body = _payload(wire, "model", "return json", prompt)
            content = body["messages"][1]["content"] if wire == "chat_completions" else body["input"][0]["content"]
            self.assertEqual(len(content), 2)
            self.assertIn(image, json.dumps(content))
        with self.assertRaises(ValueError):
            image_urls(["https://example.com/image.png"])
        with self.assertRaises(ValueError):
            image_urls(["data:image/png;base64,YmFk"])

    def test_new_pages_and_bundled_math_assets_are_served(self):
        for path in ("/factory", "/factory.js", "/factory-document.css", "/rankings", "/vendor/katex/katex.min.js", "/vendor/katex/fonts/KaTeX_Main-Regular.woff2"):
            handler = _Handler()
            self.assertTrue(self.web.handle_get(handler, path), path)
            self.assertEqual(handler.status, 200, path)
        handler = _Handler()
        self.assertFalse(self.web.handle_get(handler, "/vendor/katex/../../../../config.py"))
