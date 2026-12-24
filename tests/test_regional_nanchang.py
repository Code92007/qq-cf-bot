import hashlib
import json
from pathlib import Path
import unittest
import tempfile

from qq_cf_bot.regional import RegionalStore
from qq_cf_bot.storage import SentProblemStore

from qq_cf_bot.regional_rating import build_release


class NanchangRatingsTest(unittest.TestCase):
    def setUp(self):
        self.directory = Path(__file__).resolve().parents[1] / 'src/qq_cf_bot/catalog'
        self.cid = 'icpc-2026-南昌'
        self.catalog = json.loads((self.directory / 'regionals.json').read_text())
        self.contest = next(c for c in self.catalog['contests'] if c['id'] == self.cid)
        self.release = json.loads((self.directory / 'regional_ratings.json').read_text())

    def test_pinned_final_rows_reproduce_all_thirteen_published_ratings(self):
        rebuilt = build_release({'contests': [self.contest]}, self.directory,
            self.release['source_revision'], {}, lambda c: c['rating_evidence']['standings_path'])
        self.assertEqual(rebuilt['contests'][self.cid], self.release['contests'][self.cid])
        published = {pid: value for pid, value in self.release['problems'].items()
                     if value['contest'] == self.cid}
        self.assertEqual(rebuilt['problems'], published)
        values = [published[self.cid + ':' + label] for label in 'ABCDEFGHIJKLM']
        self.assertEqual([v['rating'] for v in values],
                         [3300, 3300, 800, 1800, 3300, 3300, 1100, 2000, 2900, 2200, 3100, 3000, 2700])
        self.assertEqual([v['accepted_teams'] for v in values],
                         [0, 0, 393, 187, 0, 0, 351, 150, 9, 80, 2, 6, 21])
        summary = rebuilt['contests'][self.cid]
        self.assertEqual((summary['official_teams'], summary['effective_teams'], summary['excluded_teams']),
                         (397, 393, 20))
        self.assertEqual([summary['medal_boundaries'][m]['teams'] for m in ('gold', 'silver', 'bronze')],
                         [40, 80, 120])

    def test_snapshot_is_anonymous_and_qoj_aliases_are_verified(self):
        path = self.directory / self.contest['rating_evidence']['standings_path']
        raw = path.read_bytes()
        snapshot = json.loads(raw)
        self.assertEqual(hashlib.sha256(raw).hexdigest(), self.contest['rating_evidence']['sha256'])
        self.assertEqual(len(snapshot['teams']), 417)
        for row in snapshot['teams']:
            self.assertEqual(set(row), {'id', 'official', 'solved', 'accepted', 'penalty_seconds', 'medal'})
        self.assertEqual([p['index'] for p in self.contest['problems']], list('ABCDEFGHIJKLM'))
        self.assertEqual(self.contest['qoj_contest_id'], 5616)
        self.assertEqual(self.contest['problem_access'], 'login_required')
        self.assertNotIn('/group/join/', json.dumps(self.contest))
        for qid, problem in enumerate(self.contest['problems'], 30487):
            self.assertEqual(problem['mapping_status'], 'verified')
            self.assertNotIn('unmapped', problem)
            self.assertEqual(problem['qoj_id'], qid)
            self.assertEqual(problem['aliases'], [f'qoj:{qid}'])
            self.assertEqual(problem['url'], f'https://qoj.ac/contest/5616/problem/{qid}')
        self.assertEqual([p['name'] for p in self.contest['problems'][8:10]], ['Min Max', 'Max Min'])
        sources = json.loads((self.directory / 'regional_2026_sources.json').read_text())
        evidence = next(c for c in sources['contests'] if c['id'] == self.cid)
        self.assertEqual(evidence['raw_source_sha256'], snapshot['source_sha256'])
        self.assertEqual(evidence['anonymous_snapshot_sha256'], self.contest['rating_evidence']['sha256'])

    def test_offline_wall_aliases_statements_and_full_export(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)/'bot.sqlite'
            SentProblemStore(path)
            store = RegionalStore(path)
            bank = store.editorials
            report = json.loads((self.directory/'regional_editorial_validation_nanchang_2026.json').read_text())
            self.assertFalse(report['online_judge'])
            self.assertEqual(bank.coverage([self.contest])[self.cid], dict(ready=13, total=13))
            export = bank.contest_markdown(self.contest)
            self.assertIn('https://qoj.ac/contest/5616', export)
            self.assertEqual(export.count('```cpp'), 13)
            self.assertNotIn('/group/join/', export)
            for problem in self.contest['problems']:
                pid, k = problem['id'], problem['index']
                self.assertEqual(store.aliases[problem['aliases'][0]], pid)
                statement = store.cached_statement(pid)
                self.assertEqual(statement.source_url, problem['url'])
                self.assertEqual(len(statement.samples), 4 if k == 'H' else 1)
                self.assertIn('非官方', bank.read(pid, 'full')['source']['title'])
                self.assertIn('<h2>题解</h2>', bank.read(pid, 'full')['html'])
                self.assertTrue(bank.read(pid, 'learning')['html'])
                self.assertEqual(len(bank.read(pid, 'hint', 2)['hints']), 2)
                self.assertIn('# ' + k + ' · ' + problem['name'], export)
                self.assertGreater(report['checks'][k]['cases'], 0)
            self.assertIn('自适应', store.cached_statement(self.cid+':G').description)
            self.assertIn('2005', store.cached_statement(self.cid+':G').description)


if __name__ == '__main__':
    unittest.main()
