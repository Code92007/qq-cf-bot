import hashlib
import json
from pathlib import Path
import tempfile
import unittest
import zipfile
from unittest.mock import patch
from urllib.parse import quote, unquote

from qq_cf_bot.regional import RegionalStore
from qq_cf_bot.regional_editorials import RegionalEditorials, render_editorial
from qq_cf_bot.models import ProblemStatement
from qq_cf_bot.storage import SentProblemStore, _statement_to_json
import test_webapp


def archived_editorial_file(path):
    repo = Path(__file__).resolve().parents[1]
    archive = repo / 'artifacts' / 'regional-editorials-before-csp-20261208.zip'
    with zipfile.ZipFile(archive) as z:
        return z.read(str(path))


class EditorialReleaseTest(unittest.TestCase):
    def test_nanjing_independent_solutions_match_accepted_sources(self):
        bank = RegionalEditorials()
        catalog = json.loads((bank.root / 'regionals.json').read_text())
        contest = next(c for c in catalog['contests'] if c['id'] == 'icpc-2026-南京')
        self.assertEqual(bank.coverage([contest])[contest['id']], {'ready':13,'total':13})
        text = bank.contest_markdown(contest)
        self.assertIn('非官方', text)
        self.assertIn('旧版验证记录。依据官方中文题面独立推导', text)
        self.assertNotIn('对应 PDF 页码', text)
        self.assertTrue(bank.metadata('icpc-2026-南京:L')['available'])
        report = json.loads((bank.root / 'regional_nanjing_2026_code_validation.json').read_text())
        for letter in 'ABCDEFGHIJKLM':
            source = Path(__file__).resolve().parents[1] / 'solutions' / 'icpc_nanjing_2026' / (letter + '.cpp')
            accepted = report['online'][letter]
            self.assertEqual(accepted['verdict'], 'AC')
            self.assertEqual(hashlib.sha256(archived_editorial_file(source.relative_to(source.parents[2]))).hexdigest(), accepted['source_sha256'])
            content = bank.content('icpc-2026-南京:' + letter)
            self.assertIn(source.read_text().strip(), content)
            self.assertIn(accepted['url'], archived_editorial_file('catalog/' + bank.entries['icpc-2026-南京:' + letter]['file']).decode())

    def test_other_2026_editorials_match_online_accepted_code(self):
        bank = RegionalEditorials()
        report = json.loads((bank.root / 'regional_2026_online_validation.json').read_text())
        repo = Path(__file__).resolve().parents[1]
        for city, series in [('长春', 'changchun'), ('乐山', 'leshan')]:
            accepted = report['contests']['ccpc-2026-' + city]
            self.assertEqual(set(accepted), set('ABCDEFGHIJKLM'))
            for letter, record in accepted.items():
                source = repo / 'solutions' / ('ccpc_' + series + '_2026') / (letter + '.cpp')
                self.assertEqual(record['verdict'], 'AC')
                self.assertEqual(hashlib.sha256(archived_editorial_file(source.relative_to(repo))).hexdigest(), record['source_sha256'])
                pid = 'ccpc-2026-' + city + ':' + letter
                entry = bank.entries[pid]
                content = bank.content(pid)
                self.assertIn(source.read_text().strip(), content)
                self.assertIn(record['url'], archived_editorial_file('catalog/' + entry['file']).decode())

    def test_three_site_first_batch_matches_online_accepted_code(self):
        bank = RegionalEditorials()
        report = json.loads((bank.root / 'regional_three_sites_2026_online_validation.json').read_text())
        repo = Path(__file__).resolve().parents[1]
        for city, series, letters in [('武汉', 'wuhan', 'ABDK'), ('成都', 'chengdu', 'DEIKM'), ('西安', 'xian', 'CHJM')]:
            cid = 'icpc-2026-' + city
            accepted = report['contests'][cid]
            self.assertEqual(set(accepted), set(letters))
            for letter, record in accepted.items():
                source = repo / 'solutions' / ('icpc_' + series + '_2026') / (letter + '.cpp')
                self.assertEqual(record['verdict'], 'AC')
                self.assertEqual(hashlib.sha256(archived_editorial_file(source.relative_to(repo))).hexdigest(), record['source_sha256'])
                pid = cid + ':' + letter
                entry = bank.entries[pid]
                content = bank.content(pid)
                self.assertIn(source.read_text().strip(), content)
                self.assertIn(record['url'], archived_editorial_file('catalog/' + entry['file']).decode())
        self.assertGreaterEqual(report['observed_minimum_submit_interval_seconds'], 90)

    def test_release_is_complete_mapped_and_matches_validation(self):
        bank = RegionalEditorials()
        catalog = json.loads((bank.root / 'regionals.json').read_text())
        problems = {p['id']: p for c in catalog['contests'] for p in c['problems']}
        self.assertTrue({'ccpc-2026-长春:'+x for x in 'ABCDEFGHIJKLM'} <= set(bank.ready()))
        self.assertTrue({'icpc-2025-上海:'+x for x in 'ABCDEFGHIJKLM'} <= set(bank.ready()))
        for pid, entry in bank.entries.items():
            report = json.loads((bank.root / entry.get('validation_report', 'regional_editorial_validation.json')).read_text())
            self.assertTrue(problems[pid]['qoj_id'])
            content = bank.content(pid)
            self.assertEqual(entry['layout'], 'csp-v1')
            self.assertIn('## 题意', content)
            self.assertIn('## 题解', content)
            file = bank.root / entry['file']
            if 'checks_by_problem' in report:
                check = report['checks_by_problem'][pid]
                expected = check['content_sha256']
                old_md = archived_editorial_file('catalog/' + entry['file'])
                self.assertEqual(hashlib.sha256(old_md).hexdigest(), check['baseline_editorial_sha256'])
            else:
                check = report['checks'][pid[-1]]
                expected = report['content_sha256'][file.name]
            if 'source_file' in entry:
                self.assertIn('## 代码', content)
                source = Path(__file__).resolve().parents[1] / entry['source_file']
                self.assertIn(source.read_text().strip(), content)
                self.assertEqual(hashlib.sha256(source.read_bytes()).hexdigest(), check['source_sha256'])
                if report['online_judge']:
                    run = report['online'][pid.rsplit(':', 1)[1]]
                    self.assertEqual(run['verdict'], 'AC')
                    self.assertEqual(run['source_sha256'], check['source_sha256'])
            self.assertGreater(len(content), 300)
            self.assertEqual(len(entry['hints']), 3)
            self.assertTrue(all(entry['hints']))
            self.assertEqual(hashlib.sha256(file.read_bytes()).hexdigest(), expected)
            self.assertTrue(check['passed'])
            self.assertIn('<h1>', bank.read(pid, 'full')['html'])
        self.assertFalse(bank.metadata('ccpc-2025-重庆:A')['available'])

    def test_markdown_is_sanitized_without_losing_headings_and_code(self):
        value = render_editorial('# Heading\n\n<script>alert(1)</script>\n\n[bad](javascript:alert)\n\n```text\na < b\n```')
        self.assertNotIn('<script', value)
        self.assertNotIn('javascript:', value)
        # Normal Markdown takes the renderer's Markdown path.
        clean = render_editorial('# Heading\n\n```text\na < b\n```')
        self.assertIn('<h1>Heading</h1>', clean)
        self.assertIn('a &lt; b', clean)
        comparison = render_editorial('# Geometry\n\nx<a：起点位于上方；x>a：起点位于下方。')
        self.assertIn('<h1>Geometry</h1>', comparison)
        self.assertIn('x&lt;a', comparison)
        self.assertIn('起点位于下方', comparison)

    def test_reading_is_private_monotonic_and_does_not_complete_problem(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'bot.sqlite'
            SentProblemStore(path)
            store = RegionalStore(path)
            pid = 'ccpc-2026-长春:I'
            before = store.progress(1)[pid]
            store.save_draft(1,pid,'自己先写下的做法',0)
            study = store.read_editorial(1,pid,'learning')
            self.assertNotIn('hints',study)
            self.assertFalse(store.detail(1,pid)['editorial']['fullViewed'])
            store.read_editorial(1,pid,'hint',2)
            store.read_editorial(1,pid,'hint',1)
            store.read_editorial(1,pid,'full')
            state = RegionalStore(path).detail(1,pid)
            self.assertEqual(state['editorial']['hintLevel'],2)
            self.assertTrue(state['editorial']['fullViewed'])
            self.assertFalse(store.detail(2,pid)['editorial']['fullViewed'])
            self.assertEqual(state['draft']['body'],'自己先写下的做法')
            after = store.progress(1)[pid]
            for key in ('oral','code','attempted','oralAttempted'):
                self.assertEqual(before[key],after[key])
            self.assertEqual(state['attempts'],[])


class EditorialAPITest(unittest.TestCase):
    setUp = test_webapp.WebApplicationTest.setUp
    tearDown = test_webapp.WebApplicationTest.tearDown

    def register(self):
        h = test_webapp._Handler({'username':'reader','displayName':'Reader','password':'password123'})
        self.app.handle_post(h,'/api/auth/register')
        return h.header('Set-Cookie').split(';',1)[0],h.json()['state']['csrfToken']

    def call(self, action, payload, cookie='', csrf=''):
        h = test_webapp._Handler(payload,cookie,csrf)
        self.app.handle_post(h,'/api/regionals/'+action)
        return h

    def test_contest_download_is_utf8_attachment_without_personal_state(self):
        handler = test_webapp._Handler()
        handler.path = '/api/regionals/editorials.md?contest='+quote('ccpc-2026-长春')
        with patch.object(self.app.regionals,'prepare',side_effect=AssertionError('offline export')):
            self.assertTrue(self.app.handle_get(handler,'/api/regionals/editorials.md'))
        self.assertEqual(handler.status,200)
        self.assertEqual(handler.header('Content-Type'),'text/markdown; charset=utf-8')
        self.assertIn("attachment;",handler.header('Content-Disposition'))
        self.assertIn('ccpc-2026-长春-题解.md',unquote(handler.header('Content-Disposition')))
        text = handler.wfile.getvalue().decode('utf-8')
        self.assertIn('13/13',text)
        self.assertEqual(text.count('<a id="problem-'),13)
        self.assertIn('### 题意',text)
        self.assertIn('### 题解',text)
        self.assertIn('qoj.ac/download.php?',text)
        self.assertLess(text.index('## A ·'),text.index('## M ·'))
        self.assertNotIn('password',text)
        self.assertEqual(len(handler.wfile.getvalue()),int(handler.header('Content-Length')))
        with self.app.regionals.store.connect() as db:
            self.assertEqual(db.execute('select count(*) from regional_editorial_reads').fetchone()[0],0)

    def test_shanghai_editorial_requires_a_training_session(self):
        path = '/api/regionals/editorials.md'
        url = path + '?contest=' + quote('icpc-2026-上海')
        guest = test_webapp._Handler()
        guest.path = url
        self.app.handle_get(guest, path)
        self.assertEqual(guest.status, 401)
        self.assertNotIn(b'3643758', guest.wfile.getvalue())
        cookie, csrf = self.register()
        reader = test_webapp._Handler({}, cookie, csrf)
        reader.path = url
        self.app.handle_get(reader, path)
        self.assertEqual(reader.status, 200)
        self.assertIn(b'3643758', reader.wfile.getvalue())
        payload = {'problemId': 'icpc-2026-上海:L', 'view': 'full'}
        self.assertEqual(self.call('editorial', payload).status, 401)
        self.assertEqual(self.call('editorial', payload, cookie, csrf).status, 200)

    def test_download_rejects_unknown_empty_and_ambiguous_contests(self):
        for query in ('','contest=../../README','contest='+quote('ccpc-2025-重庆'),
                      'contest='+quote('ccpc-2026-长春')+'&contest=',
                      'contest='+quote('ccpc-2026-长春')+'&contest='+quote('ccpc-2026-长春')):
            h = test_webapp._Handler()
            h.path = '/api/regionals/editorials.md?'+query
            self.app.handle_get(h,'/api/regionals/editorials.md')
            self.assertEqual(h.status,404)

    def test_partial_contest_download_marks_missing_problems_and_preserves_code(self):
        h = test_webapp._Handler()
        h.path = '/api/regionals/editorials.md?contest='+quote('icpc-2025-南京')
        # Keep partial coverage testable after the real collection becomes complete.
        from copy import deepcopy
        partial = RegionalEditorials()
        partial.release = deepcopy(partial.release)
        partial.entries = partial.release['problems']
        for letter in ('D', 'L'):
            partial.entries.pop('icpc-2025-南京:'+letter, None)
        partial.release.setdefault('pending_problems', {})['icpc-2025-南京:D'] = {
            'reason': '测试中的待补题解，保留全场原题号。'}
        with patch.object(self.app.regionals.store, 'editorials', partial):
            self.app.handle_get(h,'/api/regionals/editorials.md')
        self.assertEqual(h.status,200)
        text = h.wfile.getvalue().decode('utf-8')
        self.assertIn('11/13',text)
        self.assertEqual(text.count('<a id="problem-'),13)
        self.assertIn('测试中的待补题解，保留全场原题号。',text)
        self.assertIn('sua.ac/wiki/2025-icpc-nanjing/tutorial-sketch-zh.pdf',text)
        self.assertIn('```text\n',text)

    def test_public_catalog_exposes_coverage_without_editorial_text(self):
        h = test_webapp._Handler()
        self.app.handle_get(h,'/api/regional-catalog')
        self.assertEqual(h.json()['editorialContests']['ccpc-2026-长春'],{'ready':13,'total':13})
        self.assertEqual(h.json()['editorialContests']['icpc-2026-西安']['ready'],
                         sum(pid.startswith('icpc-2026-西安:') for pid in self.app.regionals.store.editorials.entries))
        self.assertNotIn('hints',json.dumps(h.json()))

    def test_explicit_reveal_requires_login_csrf_and_no_network(self):
        pid = 'ccpc-2026-长春:C'
        payload = {'problemId':pid,'view':'full'}
        self.assertEqual(self.call('editorial',payload).status,401)
        cookie,csrf = self.register()
        self.assertEqual(self.call('editorial',payload,cookie).status,403)
        with patch.object(self.app.regionals,'prepare',side_effect=AssertionError('no remote work')):
            opened = self.call('open',{'problemId':pid,'prepareStatement':False},cookie,csrf)
            self.assertEqual(opened.status,200)
            self.assertNotIn('hints',opened.json()['editorial'])
            self.assertNotIn('html',opened.json()['editorial'])
            self.assertNotIn('投票',json.dumps(opened.json(),ensure_ascii=False))
            hint = self.call('editorial',{'problemId':pid,'view':'hint','level':1},cookie,csrf)
            self.assertEqual(len(hint.json()['hints']),1)
            self.assertNotIn('html',hint.json())
            full = self.call('editorial',payload,cookie,csrf)
            self.assertEqual(full.status,200)
            self.assertIn('投票',full.json()['html'])
        public = test_webapp._Handler()
        self.app.handle_get(public,'/api/regional-catalog')
        self.assertNotIn('投票',json.dumps(public.json(),ensure_ascii=False))

    def test_cached_open_keeps_statement_and_title(self):
        cookie,csrf = self.register()
        pid = 'ccpc-2026-长春:C'
        statement = ProblemStatement('22912','无忧旋律','已缓存中文题面','输入','输出',[])
        with self.app.regionals.store.connect() as db:
            db.execute('insert into regional_statements values (?,?,?)',
                       (pid,json.dumps(_statement_to_json(statement)),'2026-10-24'))
        with patch.object(self.app.regionals,'prepare',side_effect=AssertionError('no remote work')):
            opened = self.call('open',{'problemId':pid,'prepareStatement':False},cookie,csrf)
        self.assertEqual(opened.status,200)
        self.assertEqual(opened.json()['title'],'无忧旋律')
        self.assertIn('已缓存中文题面',json.dumps(opened.json(),ensure_ascii=False))
        self.assertNotIn('statementError',opened.json())

    def test_invalid_problem_pending_source_and_invalid_levels(self):
        cookie,csrf = self.register()
        for pid in ('../../README','ccpc-2025-重庆:A'):
            h = self.call('editorial',{'problemId':pid},cookie,csrf)
            self.assertEqual(h.status,404)
        for level in (0,4,'2',True,None):
            h = self.call('editorial',{'problemId':'ccpc-2026-长春:C','view':'hint','level':level},cookie,csrf)
            self.assertEqual(h.status,400)
        for view in ('secret',None,[],{}):
            self.assertEqual(self.call('editorial',{'problemId':'ccpc-2026-长春:C','view':view},cookie,csrf).status,400)


if __name__ == '__main__':
    unittest.main()
