import hashlib
import json
from pathlib import Path
import unittest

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

    def test_snapshot_is_anonymous_and_mapping_remains_explicitly_pending(self):
        path = self.directory / self.contest['rating_evidence']['standings_path']
        raw = path.read_bytes()
        snapshot = json.loads(raw)
        self.assertEqual(hashlib.sha256(raw).hexdigest(), self.contest['rating_evidence']['sha256'])
        self.assertEqual(len(snapshot['teams']), 417)
        for row in snapshot['teams']:
            self.assertEqual(set(row), {'id', 'official', 'solved', 'accepted', 'penalty_seconds', 'medal'})
        self.assertEqual([p['index'] for p in self.contest['problems']], list('ABCDEFGHIJKLM'))
        for problem in self.contest['problems']:
            self.assertEqual(problem['mapping_status'], 'pending')
            self.assertTrue(problem['unmapped'])
            self.assertEqual(problem['aliases'], [])
        sources = json.loads((self.directory / 'regional_2026_sources.json').read_text())
        evidence = next(c for c in sources['contests'] if c['id'] == self.cid)
        self.assertEqual(evidence['raw_source_sha256'], snapshot['source_sha256'])
        self.assertEqual(evidence['anonymous_snapshot_sha256'], self.contest['rating_evidence']['sha256'])


if __name__ == '__main__':
    unittest.main()
