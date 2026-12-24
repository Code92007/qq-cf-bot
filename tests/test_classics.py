import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from urllib.parse import urlsplit

from qq_cf_bot.config import Config
from qq_cf_bot.core import ChallengeService
from qq_cf_bot.webapp import WebApplication
from test_webapp import _Handler


class ClassicsTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        with patch.dict('os.environ', {'BOT_DATA_DIR': self.temp.name, 'WEB_COOKIE_SECURE': 'false',
                                      'JUDGE_ENABLED': 'false', 'CF_SUBMIT_ENABLED': 'false'}, clear=True):
            self.config = Config.from_env()
        self.web = WebApplication(self.config, ChallengeService(self.config))

    def tearDown(self):
        self.temp.cleanup()

    def register(self, name):
        handler = _Handler({'username': name, 'displayName': name.title(), 'password': 'password123'})
        self.web.handle_post(handler, '/api/auth/register')
        self.assertEqual(handler.status, 201)
        return handler.header('Set-Cookie').split(';', 1)[0], handler.json()['state']['csrfToken']

    def update(self, cookie, csrf, key='node:prefix', value='mastered', **extra):
        handler = _Handler({'key': key, 'value': value, **extra}, cookie=cookie, csrf=csrf)
        self.web.handle_post(handler, '/api/classics/progress')
        return handler

    def test_public_page_assets_and_private_progress(self):
        for path, mime in [('/classics', 'text/html'), ('/classics/', 'text/html'),
                           ('/classics.js', 'text/javascript'), ('/classics-core.js', 'text/javascript'),
                           ('/classics-base.css', 'text/css'), ('/classics.css', 'text/css'), ('/classics-data.json', 'application/json')]:
            with self.subTest(path=path):
                handler = _Handler()
                self.assertTrue(self.web.handle_get(handler, path))
                self.assertEqual(handler.status, 200)
                self.assertIn(mime, handler.header('Content-Type'))
                self.assertIn("script-src 'self'", handler.header('Content-Security-Policy'))
        handler = _Handler()
        self.web.handle_get(handler, '/api/classics/progress')
        self.assertEqual(handler.status, 401)
        self.assertEqual(self.update('', '').status, 401)

    def test_progress_is_owner_scoped_persistent_and_reversible(self):
        alice, token_a = self.register('alice')
        bob, token_b = self.register('bob')
        self.assertEqual(self.update(alice, token_a, owner_id=2).json()['progress'], {'node:prefix': 'mastered'})
        self.assertEqual(self.update(bob, token_b, 'node:prefix', 'learning').json()['progress'], {'node:prefix': 'learning'})
        self.assertEqual(self.update(alice, token_a, 'problem:cses-1646', 'done').status, 200)
        self.web = WebApplication(self.config, ChallengeService(self.config))
        handler = _Handler(cookie=alice)
        self.web.handle_get(handler, '/api/classics/progress')
        self.assertEqual(handler.json()['progress'], {'node:prefix': 'mastered', 'problem:cses-1646': 'done'})
        result = self.update(alice, token_a, value='new')
        self.assertEqual(result.json()['progress'], {'problem:cses-1646': 'done'})
        self.assertEqual(self.update(alice, token_a, 'problem:cses-1646', 'new').json()['progress'], {})
        with self.web.service.store._connect() as db:
            self.assertEqual(db.execute("select count(*) from classic_progress where owner_id=1").fetchone()[0], 0)

    def test_mutation_requires_csrf_and_rejects_untrusted_items(self):
        cookie, csrf = self.register('alice')
        self.assertEqual(self.update(cookie, '').status, 403)
        for key, value, status in [('node:missing', 'mastered', 404), ('node:prefix', 'done', 400),
                                   ('problem:cses-1646', 'mastered', 400), ('node:prefix', True, 400),
                                   (['node:prefix'], 'mastered', 404), ('node:prefix', {'x': 1}, 400)]:
            with self.subTest(key=key, value=value):
                self.assertEqual(self.update(cookie, csrf, key, value).status, status)
        handler = _Handler(cookie=cookie)
        self.web.handle_get(handler, '/api/classics/progress')
        self.assertEqual(handler.json()['progress'], {})

    def test_catalog_has_acyclic_dependencies_and_verified_reading_references(self):
        root = Path(__file__).parents[1] / 'src/qq_cf_bot/web'
        catalog = json.loads((root / 'classics-data.json').read_text())
        iceberg = {node['id']: node for node in json.loads((root / 'iceberg-data.json').read_text())['topics']}
        nodes = {node['id']: node for node in catalog['nodes']}
        self.assertEqual(len(nodes), len(catalog['nodes']))
        self.assertEqual(len({node['title'] for node in nodes.values()}), len(nodes))
        categories = {item['id'] for item in catalog['categories']}
        self.assertEqual({node['category'] for node in nodes.values()}, categories)
        active, checked = set(), {}
        def depth(id):
            self.assertIn(id, nodes)
            self.assertNotIn(id, active, 'dependency cycle')
            if id in checked:
                return checked[id]
            active.add(id)
            value = max((depth(p) + 1 for p in nodes[id]['prerequisites']), default=0)
            active.remove(id)
            checked[id] = value
            return value
        problems = {}
        for node in nodes.values():
            self.assertEqual(node['depth'], depth(node['id']))
            self.assertEqual(len(node['prerequisites']), len(set(node['prerequisites'])))
            self.assertEqual(node['reading']['url'], iceberg[node['topicId']]['url'])
            for field in ['summary', 'recognition', 'pitfall', 'mastery']:
                self.assertGreater(len(node[field]), 8)
            self.assertEqual(len(node['hints']), 2)
            self.assertTrue(node['problems'])
            for p in node['problems']:
                self.assertEqual(p['url'], 'https://cses.fi/problemset/task/' + p['id'][5:])
                self.assertEqual(urlsplit(p['url']).hostname, 'cses.fi')
                if p['id'] in problems:
                    self.assertEqual(problems[p['id']], p['url'])
                problems[p['id']] = p['url']
        self.assertGreaterEqual(len(nodes), 30)
        self.assertGreaterEqual(len(problems), len(nodes))
        self.assertGreaterEqual(sum(not node['prerequisites'] for node in nodes.values()), 8)
        for name in ['index', 'iceberg', 'lists', 'pool', 'regionals', 'factory', 'rankings']:
            self.assertIn('href="/classics"', (root / (name + '.html')).read_text())
