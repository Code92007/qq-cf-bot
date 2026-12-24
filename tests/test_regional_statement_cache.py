import json
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import Mock

from qq_cf_bot.core import ChallengeError
from qq_cf_bot.models import CFProblem, ProblemStatement
from qq_cf_bot.regional import RegionalApplication, RegionalStore
from qq_cf_bot.regional_statements import seed_cached_statements
from qq_cf_bot.storage import SentProblemStore


class RegionalStatementCacheTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / 'bot.sqlite3'
        self.base = SentProblemStore(self.path)
        self.store = RegionalStore(self.path)
        self.app = RegionalApplication.__new__(RegionalApplication)
        self.app.store = self.store
        self.app.service = Mock()
        self.app.prepare_lock = threading.Lock()
        self.app.qoj_statement = Mock(side_effect=AssertionError('unexpected QOJ request'))
        self.app.service.fetch_statement.side_effect = AssertionError('unexpected fetch')
        self.app.service._translate_and_cache_if_needed.side_effect = AssertionError('unexpected translation')
        self.chinese = ProblemStatement('x', '中文标题', '给定一个整数数组，求满足条件的排列。', '输入数组。', '输出排列。', [])
        self.english = ProblemStatement('x', 'Array order', 'You are given an array. Find a permutation satisfying all constraints.', 'Read the array elements.', 'Print the resulting permutation.', [])
        self.pid = 'icpc-2024-杭州:A'

    def tearDown(self):
        self.tmp.cleanup()

    def cache(self, statement, *, qoj=False, translated=True):
        p = self.store.problem(self.pid)
        problem = CFProblem(0, 'QOJ' + str(p['qoj_id']), '', 0) if qoj else CFProblem(p['cf_contest_id'], p['index'], '', 0)
        self.base.cache_statement(problem, statement, source='test', translated=translated)

    def test_chengdu_complete_and_other_contests_remain_on_demand(self):
        ready = self.store.wall(1)['ready']
        expected = {f'{contest}:{letter}' for contest in ['icpc-2026-成都','icpc-2026-武汉','icpc-2026-南京','icpc-2026-南昌','ccpc-2026-乐山','icpc-2026-沈阳','ccpc-2026-荆州'] for letter in ('ABCDEFGHIJKLMN' if '荆州' in contest else 'ABCDEFGHIJKLM')}
        expected.update({'icpc-2026-西安:G', 'icpc-2026-西安:L'})
        expected.update({'ccpc-2026-厦门:' + letter for letter in 'ABCDEFGHIJKLM'})
        expected.update({'icpc-2026-上海:' + letter for letter in 'ABCDEFGHIJKLM'})
        self.assertEqual(set(ready), expected)
        for pid in ready:
            _, statement = self.app.prepare(pid)
            self.assertTrue(statement.description)
            contest_id = next(cid for site,cid in [('成都','4600'),('武汉','4694'),('南京','4686'),('乐山','4685'),('沈阳','4699'),('荆州','4706'),('西安','4593'),('厦门','4922'),('上海','5575'),('南昌','5616')] if site in pid)
            self.assertIn('/contest/' + contest_id + '/problem/', statement.source_url)
        h = self.app.prepare('icpc-2026-成都:H')[1]
        self.assertIn('2n-3', h.description)
        self.assertIn('自适应', h.description)
        self.assertIn('a_i>a_j', h.output_format)
        self.assertIn('! p_1 p_2 ... p_n', h.output_format)
        self.assertIn('? 1 2', h.hint)
        self.assertEqual(len(self.app.prepare('icpc-2026-成都:D')[1].samples), 2)
        self.app.qoj_statement.assert_not_called()

    def test_november17_cache_preserves_interaction_and_local_figures(self):
        for cid, letters in [('ccpc-2026-荆州', 'ABCDEFGHIJKLMN'), ('icpc-2026-沈阳', 'ABCDEFGHIJKLM')]:
            for letter in letters:
                _, statement = self.app.prepare(cid + ':' + letter)
                self.assertTrue(statement.samples)
                self.assertNotIn('qoj.ac/images', statement.description + statement.hint)
        guessing = self.app.prepare('ccpc-2026-荆州:G')[1]
        self.assertIn('恰好 $K$ 次', guessing.input_format)
        average = self.app.prepare('icpc-2026-沈阳:I')[1]
        self.assertIn('刷新输出缓冲区', average.input_format)
        self.assertIn('交互题', average.output_format)
        picture = self.app.prepare('ccpc-2026-荆州:A')[1]
        self.assertIn('/statement-nov17-2026-problem_25405_1.png', picture.hint)
        self.app.qoj_statement.assert_not_called()
        self.app.service.fetch_statement.assert_not_called()
        self.app.service._translate_and_cache_if_needed.assert_not_called()

    def test_xiamen_all_statements_open_offline_with_exact_original_pages(self):
        root = Path(__file__).resolve().parents[1] / 'src/qq_cf_bot/web'
        for i, letter in enumerate('ABCDEFGHIJKLM'):
            _, statement = self.app.prepare('ccpc-2026-厦门:' + letter)
            problem = self.store.problem('ccpc-2026-厦门:' + letter)
            self.assertEqual(problem['qoj_id'], 27921 + i)
            self.assertEqual(problem['aliases'], ['qoj:' + str(27921 + i)])
            self.assertEqual(statement.source_url, 'https://qoj.ac/contest/4922/problem/' + str(27921 + i))
            self.assertTrue(statement.samples)
            self.assertIn('statement-xiamen-2026-' + letter + '.pdf', statement.description)
            self.assertTrue((root / ('statement-xiamen-2026-' + letter + '.pdf')).read_bytes().startswith(b'%PDF'))
            self.assertIn('statement-xiamen-2026-page-%02d.png' % (3 + i * 2), statement.description)
            rendered = self.app.statement_json(statement)['description']
            self.assertIn('<img ', rendered)
            self.assertIn('src="/statement-xiamen-2026-page-', rendered)
            self.assertIn('href="/statement-xiamen-2026-' + letter + '.pdf"', rendered)
            self.assertNotIn('qoj.ac/images', rendered)
        self.assertEqual(self.app.prepare('ccpc-2026-厦门:C')[1].samples[0][1], '6\n3\n443664159\n894284901')
        self.assertEqual(len(self.app.prepare('ccpc-2026-厦门:I')[1].samples), 4)
        self.app.qoj_statement.assert_not_called()
        self.app.service.fetch_statement.assert_not_called()
        self.app.service._translate_and_cache_if_needed.assert_not_called()

    def test_nanjing_preserves_formulas_samples_and_two_run_protocol(self):
        e = self.app.prepare('icpc-2026-南京:E')[1]
        self.assertEqual(len(e.samples), 4)
        f = self.app.prepare('icpc-2026-南京:F')[1]
        self.assertIn('1500', f.description)
        self.assertIn('|', f.description)
        l = self.app.prepare('icpc-2026-南京:L')[1]
        self.assertEqual(len(l.samples), 2)
        self.assertIn('第二次运行', l.input_format)
        self.assertIn('顺序', l.input_format)
        self.assertIn('n', l.description)
        m = self.app.prepare('icpc-2026-南京:M')[1]
        self.assertIn('statement-nanjing-2026-problem_24866_1.png', m.hint + m.description)
        self.app.qoj_statement.assert_not_called()

    def test_existing_training_cache_is_reused_and_survives_restart(self):
        self.cache(self.chinese)
        self.app.statement_json = Mock(return_value={'description': 'cached'})
        opened = self.app.post({'user_id': 1}, 'open', {'problemId': self.pid, 'prepareStatement': False})
        self.assertEqual(opened['statement'], {'description': 'cached'})
        self.assertEqual(self.app.prepare(self.pid)[1], self.chinese)
        self.assertEqual(RegionalStore(self.path).cached_statement(self.pid), self.chinese)
        self.app.service._translate_and_cache_if_needed.assert_not_called()

    def test_existing_qoj_cache_is_promoted_on_startup(self):
        self.cache(self.chinese, qoj=True)
        restarted = RegionalStore(self.path)
        self.assertIn(self.pid, restarted.wall(1)['ready'])
        self.assertEqual(restarted.cached_statement(self.pid), self.chinese)

    def test_raw_cached_statement_can_be_translated_without_refetch(self):
        self.cache(self.english, qoj=True, translated=False)
        self.app.service._translate_and_cache_if_needed.side_effect = None
        self.app.service._translate_and_cache_if_needed.return_value = self.chinese
        self.assertEqual(self.app.prepare(self.pid)[1], self.chinese)
        self.assertEqual(self.app.prepare(self.pid)[1], self.chinese)
        self.app.service._translate_and_cache_if_needed.assert_called_once()
        self.app.qoj_statement.assert_not_called()

    def test_failed_translation_keeps_raw_cache_for_retry(self):
        self.cache(self.english, translated=False)
        self.app.service._translate_and_cache_if_needed.side_effect = None
        self.app.service._translate_and_cache_if_needed.return_value = self.english
        with self.assertRaises(ChallengeError):
            self.app.prepare(self.pid)
        self.assertNotIn(self.pid, self.store.wall(1)['ready'])
        self.app.service._translate_and_cache_if_needed.return_value = self.chinese
        self.assertEqual(self.app.prepare(self.pid)[1], self.chinese)
        self.app.qoj_statement.assert_not_called()

    def test_english_is_not_ready_even_if_old_cache_flag_says_translated(self):
        self.cache(self.english, translated=True)
        restarted = RegionalStore(self.path)
        self.assertIsNone(restarted.cached_statement(self.pid))
        self.assertNotIn(self.pid, restarted.wall(1)['ready'])

    def test_existing_usable_local_statement_is_preserved(self):
        pid = 'icpc-2026-成都:H'
        with self.store.connect() as db:
            db.execute('update regional_statements set updated_at=? where problem_id=?', ('preserve-me', pid))
        RegionalStore(self.path)
        with self.store.connect() as db:
            self.assertEqual(db.execute('select updated_at from regional_statements where problem_id=?', (pid,)).fetchone()[0], 'preserve-me')

    def test_release_requires_verified_problem_alias(self):
        path = Path(self.tmp.name) / 'invalid.json'
        path.write_text(json.dumps({'published_at': 'now', 'problems': {self.pid: {'problem_key': 'qoj:0'}}}))
        with self.store.connect() as db, self.assertRaises(ValueError):
            seed_cached_statements(db, self.store.problems, path)


if __name__ == '__main__':
    unittest.main()
