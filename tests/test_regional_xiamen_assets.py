import hashlib
from pathlib import Path
import unittest

import test_webapp


class XiamenAssetsTest(unittest.TestCase):
    setUp = test_webapp.WebApplicationTest.setUp
    tearDown = test_webapp.WebApplicationTest.tearDown

    def test_original_statement_assets_are_served_without_login(self):
        root = Path(__file__).resolve().parents[1] / 'src/qq_cf_bot/web'
        assets = sorted(root.glob('statement-xiamen-2026-*'))
        self.assertEqual(sum(p.suffix == '.pdf' for p in assets), 13)
        for path in assets:
            handler = test_webapp._Handler()
            handler.path = '/' + path.name
            self.assertTrue(self.app.handle_get(handler, handler.path))
            self.assertEqual(handler.status, 200)
            self.assertEqual(handler.header('Content-Type'), 'application/pdf' if path.suffix == '.pdf' else 'image/png')
            self.assertEqual(hashlib.sha256(handler.wfile.getvalue()).digest(), hashlib.sha256(path.read_bytes()).digest())
        handler = test_webapp._Handler()
        self.assertFalse(self.app.handle_get(handler, '/statement-xiamen-2026-../../catalog/regionals.json'))


if __name__ == '__main__':
    unittest.main()
