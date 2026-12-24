"""Keep published editorials tied to the code that passed the real judge."""
import hashlib
import json
from pathlib import Path
import unittest

from qq_cf_bot.regional_editorials import RegionalEditorials
from test_regional_editorials import archived_editorial_file


class XiamenEditorialReleaseTest(unittest.TestCase):
    def test_all_thirteen_editorials_match_accepted_sources(self):
        bank = RegionalEditorials()
        repo = Path(__file__).resolve().parents[1]
        contest_id = 'ccpc-2026-厦门'
        catalog = json.loads((bank.root / 'regionals.json').read_text())
        contest = next(c for c in catalog['contests'] if c['id'] == contest_id)
        self.assertEqual(bank.coverage([contest])[contest_id], {'ready': 13, 'total': 13})
        report = json.loads((bank.root / 'regional_editorial_validation_xiamen_2026.json').read_text())
        self.assertEqual(set(report['online']), set('ABCDEFGHIJKLM'))
        self.assertTrue(report['online_judge'])
        self.assertFalse(report['official'])
        for letter in 'ABCDEFGHIJKLM':
            with self.subTest(letter=letter):
                source = repo / 'solutions' / 'ccpc_xiamen_2026' / (letter + '.cpp')
                accepted = report['online'][letter]
                self.assertEqual(accepted['verdict'], 'AC')
                archived = archived_editorial_file(source.relative_to(repo))
                self.assertEqual(hashlib.sha256(archived).hexdigest(), accepted['source_sha256'])
                content = bank.content(contest_id + ':' + letter)
                self.assertIn(source.read_text().strip(), content)
                entry = bank.entries[contest_id + ':' + letter]
                archived_md = archived_editorial_file('catalog/' + entry['file'])
                self.assertIn(accepted['url'], archived_md.decode())
                self.assertTrue(report['checks'][letter]['oracle']['passed'])
                self.assertTrue(report['checks'][letter]['passed'])
                self.assertEqual(hashlib.sha256(archived_md).hexdigest(), report['content_sha256'][Path(entry['file']).name])
                if letter in 'EGJM':
                    self.assertTrue(report['checks'][letter]['independent_checker']['passed'])
        markdown = bank.contest_markdown(contest)
        self.assertIn('已收录 13/13 题', markdown)
        self.assertEqual(markdown.count('### 题解'), 13)


if __name__ == '__main__':
    unittest.main()
