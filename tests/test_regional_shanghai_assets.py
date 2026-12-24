import hashlib
import json
from pathlib import Path
import unittest

import test_webapp


class ShanghaiAssetsTest(unittest.TestCase):
    setUp = test_webapp.WebApplicationTest.setUp
    tearDown = test_webapp.WebApplicationTest.tearDown

    def test_original_pages_and_pdfs_require_a_session(self):
        register = test_webapp._Handler({"username": "alice", "displayName": "Alice", "password": "password123"})
        self.assertTrue(self.app.handle_post(register, "/api/auth/register"))
        self.assertEqual(register.status, 201)
        cookie = register.header("Set-Cookie").split(";", 1)[0]
        assets = sorted(self.app.static_dir.glob("statement-shanghai-2026-*"))
        self.assertEqual([p.suffix for p in assets].count(".pdf"), 13)
        self.assertEqual([p.suffix for p in assets].count(".png"), 23)
        for path in assets:
            with self.subTest(asset=path.name):
                url = "/" + path.name
                guest = test_webapp._Handler()
                self.assertTrue(self.app.handle_get(guest, url))
                self.assertEqual(guest.status, 401)
                self.assertEqual(guest.header("Cache-Control"), "no-store")
                self.assertEqual(guest.json()["error"], "authentication_required")

                member = test_webapp._Handler(cookie=cookie)
                self.assertTrue(self.app.handle_get(member, url))
                self.assertEqual(member.status, 200)
                self.assertEqual(member.header("Cache-Control"), "no-store")
                mime = "application/pdf" if path.suffix == ".pdf" else "image/png"
                self.assertEqual(member.header("Content-Type"), mime)
                self.assertEqual(hashlib.sha256(member.wfile.getvalue()).digest(),
                                 hashlib.sha256(path.read_bytes()).digest())

    def test_public_catalog_shows_problems_without_statement_content(self):
        guest = test_webapp._Handler()
        self.assertTrue(self.app.handle_get(guest, "/api/regional-catalog"))
        self.assertEqual(guest.status, 200)
        catalog = guest.json()
        contest = next(c for c in catalog["contests"] if c["id"] == "icpc-2026-上海")
        self.assertEqual([p["index"] for p in contest["problems"]], list("ABCDEFGHIJKLM"))
        public_json = json.dumps(catalog, ensure_ascii=False)
        self.assertNotIn("statement-shanghai-2026-", public_json)
        cache_file = Path(self.app.static_dir).parent / "catalog/regional_statements.json"
        cached = json.loads(cache_file.read_text(encoding="utf-8"))["problems"]
        for problem in contest["problems"]:
            with self.subTest(problem=problem["id"]):
                first_paragraph = cached[problem["id"]]["statement"]["description"].split("\n\n")[0]
                self.assertNotIn(first_paragraph, public_json)
                self.assertTrue({"statement", "description", "samples", "input_format", "output_format"}
                                .isdisjoint(problem))


if __name__ == "__main__":
    unittest.main()
