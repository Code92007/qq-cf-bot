import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from qq_cf_bot.core import ChallengeError
from qq_cf_bot.models import CFProblem, JudgeResult, ProblemStatement
from qq_cf_bot.regional import RegionalStore, normalize_record, problem_key
from qq_cf_bot.regional_sync import SubmissionSync, parse_nowcoder
from qq_cf_bot.storage import SentProblemStore
import test_webapp
_Handler = test_webapp._Handler


class RegionalStoreTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.path=Path(self.temp.name)/'db.sqlite'
        self.base=SentProblemStore(self.path)
        self.store=RegionalStore(self.path)
        self.pid='icpc-2024-杭州:A'

    def tearDown(self):
        self.temp.cleanup()

    def test_aliases_normalize_across_platforms(self):
        for platform,pid in [('cf','CF105657A'),('vjudge','CodeForces-105657A'),('vjudge','Gym-105657A'),('luogu','CF105657A'),('codeforces','https://codeforces.com/gym/105657/problem/A')]:
            self.assertEqual(problem_key(platform,pid),'codeforces:105657A')
        self.assertEqual(problem_key('vjudge','QOJ-9726'),'qoj:9726')
        self.assertEqual(problem_key('vjudge','洛谷-P17121'),'luogu:P17121')
        self.assertEqual(self.store.aliases['qoj:9726'],self.store.aliases['codeforces:105657A'])
        self.assertEqual(self.store.aliases['qoj:15314'],self.store.aliases['luogu:P17121'])
        with self.assertRaises(ValueError):
            problem_key('cf','https://evil.example/105657A')

    def test_catalog_seasons_cover_all_qoj_regional_sites(self):
        expected={
            2018:{'ICPC':{'香港','北京','南京','徐州','沈阳','焦作','青岛'},'CCPC':{'吉林','桂林','秦皇岛'}},
            2019:{'ICPC':{'香港','南京','上海','徐州','银川','南昌','沈阳'},'CCPC':{'厦门','哈尔滨','秦皇岛'}},
            2020:{'ICPC':{'济南','澳门','南京','上海','沈阳','银川','昆明'},'CCPC':{'威海','绵阳','秦皇岛','长春'}},
            2021:{'ICPC':{'济南','昆明','澳门','南京','上海','沈阳'},'CCPC':{'广州','桂林','哈尔滨','威海'}},
            2022:{'ICPC':{'杭州','香港','济南','南京','沈阳','西安','合肥'},'CCPC':{'威海','广州','桂林','绵阳'}},
            2023:{'ICPC':{'杭州','合肥','济南','澳门','南京','沈阳','西安'},'CCPC':{'桂林','哈尔滨','秦皇岛','深圳'}},
            2024:{'ICPC':{'成都','杭州','香港','昆明','南京','上海','沈阳'},'CCPC':{'哈尔滨','济南','郑州','重庆'}},
            2025:{'ICPC':{'成都','香港','南京','上海','沈阳','武汉','西安'},'CCPC':{'哈尔滨','济南','郑州','重庆'}},
        }
        for year,series in expected.items():
            for name,sites in series.items():
                self.assertEqual({c['site'] for c in self.store.contests if c['year']==year and c['series']==name and c.get('stage')!='final'},sites)
                finals=[c for c in self.store.contests if c['year']==year and c['series']==name and c.get('stage')=='final']
                self.assertEqual(len(finals),1)
                self.assertTrue(all(p['aliases'] for p in finals[0]['problems']))
        self.assertEqual(len(self.store.contests), 112)
        self.assertEqual(len(self.store.problems), 1408)
        for p in self.store.problems.values():
            if p.get('qoj_id'):
                self.assertIn('qoj:'+str(p['qoj_id']),p['aliases'])
            self.assertTrue(p['aliases'] or p.get('unmapped'))
        self.assertIn('nowcoder:220443', self.store.aliases)
        self.assertNotIn('codeforces:102769C', self.store.aliases)

    def test_2026_changchun_uses_published_qoj_contest_link(self):
        contest = next(c for c in self.store.contests if c['id'] == 'ccpc-2026-长春')
        self.assertEqual(contest['source_url'], 'https://qoj.ac/contest/4582')
        self.assertEqual(contest['qoj_url'], contest['source_url'])
        self.assertEqual(contest['qoj_contest_id'], 4582)
        self.assertEqual(contest['source_label'], 'QOJ')
        self.assertIn({'url': contest['ranklist_url'], 'label': '原榜单'}, contest['source_links'])
        self.assertNotIn('尚未公布', contest['mapping_note'])
        self.assertEqual([p['index'] for p in contest['problems']], list('ABCDEFGHIJKLM'))
        self.assertEqual([p['qoj_id'] for p in contest['problems']], list(range(22910,22923)))
        self.assertTrue(all(p['aliases'] == ['qoj:'+str(p['qoj_id'])] and not p.get('unmapped') for p in contest['problems']))

    def test_2018_catalog_uses_verified_gym_aliases_and_explicit_pending_hongkong(self):
        self.assertEqual(self.store.aliases['codeforces:102055A'], 'ccpc-2018-Final:A')
        self.assertEqual(self.store.aliases['codeforces:102056D'], 'icpc-2018-ECFinal:D')
        self.assertEqual(self.store.aliases['codeforces:104270M'], 'icpc-2018-青岛:M')
        hongkong = next(c for c in self.store.contests if c['id'] == 'icpc-2018-香港')
        self.assertEqual(hongkong['catalog_status'], 'pending_problem_list')
        self.assertEqual(hongkong['problems'], [])

    def test_final_platform_evidence_merges_with_existing_practice(self):
        pid='icpc-2021-ECFinal:A'
        self.store.save_draft(1,self.pid,'保留原来的草稿',0)
        self.store.add_evidence(1,'sync',[normalize_record({'platform':'vjudge','problem_id':'Gym-103861A','verdict':'AC'})])
        self.store.add_evidence(1,'qoj',[normalize_record({'platform':'qoj','problem_id':'6501','verdict':'AC'})])
        self.store.add_evidence(1,'qoj',[normalize_record({'platform':'qoj','problem_id':'9837','verdict':'AC'})])
        self.assertTrue(self.store.progress(1)[pid]['code'])
        self.assertTrue(self.store.progress(1)['ccpc-2022-Final:A']['code'])
        self.assertTrue(self.store.progress(1)['ccpc-2021-Final:A']['code'])
        self.assertEqual(self.store.aliases['qoj:9837'], self.store.aliases['codeforces:103860A'])
        self.assertEqual(self.store.detail(1,self.pid)['draft']['body'],'保留原来的草稿')

    def test_nowcoder_pagination_and_result_detection(self):
        page='<table><tr><td><a href="/acm/problem/123">题目</a></td><td>2025-01-02 12:34:56 答案正确</td></tr></table><a data-page="3">末页</a>practice-coding'
        records,last=parse_nowcoder(page,'12345',1)
        self.assertFalse(last);self.assertEqual(records[0]['verdict'],'AC')
        self.assertEqual(records[0]['key'],'nowcoder:123')
        with self.assertRaises(RuntimeError):parse_nowcoder('practice-coding Please login','12345',1)

    def test_drafts_isolated_and_conflicts_preserve_data(self):
        r=self.store.save_draft(1,self.pid,'并查集',0)
        self.assertEqual(r['version'],1)
        with self.assertRaises(ChallengeError):
            self.store.save_draft(1,self.pid,'旧窗口覆盖',0)
        self.assertEqual(self.store.detail(1,self.pid)['draft']['body'],'并查集')
        self.assertEqual(self.store.detail(2,self.pid)['draft']['body'],'')
        again=RegionalStore(self.path)
        self.assertEqual(again.detail(1,self.pid)['draft']['body'],'并查集')
        self.store.save_draft(1,'icpc-2024-杭州:B','另一题',0)
        self.assertEqual(self.store.detail(1,self.pid)['draft']['body'],'并查集')

    def test_progress_wa_oral_and_true_ac_are_independent(self):
        self.store.attempt(1,self.pid,'test_req_1','oral','思路',True,'ORAL_ACCEPTED','通过')
        wa=normalize_record({'platform':'codeforces','problem_id':'105657A','verdict':'WA'})
        self.store.add_evidence(1,'test',[wa])
        p=self.store.progress(1)[self.pid]
        self.assertTrue(p['oral']);self.assertTrue(p['attempted']);self.assertFalse(p['code'])
        self.store.attempt(1,self.pid,'test_req_2','code','代码',True,'LLM_ACCEPTED','静态审核')
        self.assertFalse(self.store.progress(1)[self.pid]['code'])
        ac=normalize_record({'platform':'vjudge','problem_id':'CodeForces-105657A','verdict':'Accepted'})
        self.store.add_evidence(1,'sync',[ac])
        self.store.attempt(1,self.pid,'test_req_3','oral','复习失败',False,'ORAL_REVIEW','修改')
        p=self.store.progress(1)[self.pid]
        self.assertTrue(p['oral']);self.assertTrue(p['code'])
        self.assertFalse(self.store.progress(2)[self.pid]['oral'])
        self.assertFalse(self.store.progress(2)[self.pid]['code'])

    def test_import_preview_confirmation_idempotency_and_revoke(self):
        data='platform,problem_id,verdict\ncodeforces,105657A,AC\ncodeforces,105657A,AC\nqoj,999999,WA\ncodeforces,broken,AC\n'
        preview=self.store.preview_import(1,data)
        self.assertEqual(preview['matched'],1)
        self.assertEqual(preview['duplicates'],1)
        self.assertEqual(preview['invalidCount'],1)
        self.assertEqual(preview['unmatchedCount'],1)
        self.assertFalse(self.store.progress(1)[self.pid]['code'])
        with self.assertRaises(ValueError):self.store.confirm_import(2,preview['token'])
        self.store.confirm_import(1,preview['token'])
        self.store.confirm_import(1,preview['token'])
        self.assertTrue(self.store.progress(1)[self.pid]['code'])
        second=self.store.preview_import(1,data)
        self.store.confirm_import(1,second['token'])
        self.store.revoke_import(1,preview['token'])
        self.assertTrue(self.store.progress(1)[self.pid]['code'])
        self.store.revoke_import(1,second['token'])
        self.assertFalse(self.store.progress(1)[self.pid]['code'])

    def test_unknown_time_and_rejudged_submission_identity(self):
        a=normalize_record({'platform':'codeforces','handle':'alice','problem_id':'105657A','submission_id':123,'verdict':'TESTING'})
        b=normalize_record({'platform':'codeforces','handle':'alice','problem_id':'105657A','submission_id':123,'verdict':'OK'})
        self.assertIsNone(a['time']);self.assertEqual(a['fingerprint'],b['fingerprint'])
        self.store.add_evidence(1,'sync',[a]);self.store.add_evidence(1,'sync',[b])
        self.assertTrue(self.store.progress(1)[self.pid]['code'])
        with self.assertRaises(ValueError):normalize_record({'platform':'qoj','problem_id':'9726','verdict':'AC','submitted_at':'2025-01-01T12:00:00'})

    def test_retry_idempotency_rejects_reused_payload(self):
        self.store.attempt(1,self.pid,'req_same_1','oral','思路',True,'ORAL_ACCEPTED','通过')
        self.assertTrue(self.store.cached_attempt(1,self.pid,'req_same_1','oral','思路')['accepted'])
        self.assertIsNone(self.store.cached_attempt(2,self.pid,'req_same_1','oral','思路'))
        with self.assertRaises(ChallengeError):self.store.cached_attempt(1,self.pid,'req_same_1','oral','另一份思路')

    def test_sync_failure_does_not_advance_cursor_or_delete_evidence(self):
        with self.store.connect() as db:
            db.execute("insert into regional_bindings(user_id,platform,handle,cursor,last_sync) values (1,'codeforces','alice',31,1)")
            binding=dict(db.execute('select * from regional_bindings').fetchone())
        self.store.add_evidence(1,'binding:1',[normalize_record({'platform':'codeforces','problem_id':'105657A','verdict':'AC'})])
        sync=SubmissionSync(self.store,None)
        with patch('qq_cf_bot.regional_sync.fetch_page',side_effect=RuntimeError('403')):
            sync._run(binding)
        with self.store.connect() as db:r=db.execute('select * from regional_bindings').fetchone()
        self.assertEqual(r['cursor'],31);self.assertEqual(r['last_sync'],1);self.assertEqual(r['status'],'failed')
        self.assertTrue(self.store.progress(1)[self.pid]['code'])

    def test_historical_cursor_does_not_skip_capped_page(self):
        with self.store.connect() as db:
            db.execute("insert into regional_bindings(user_id,platform,handle) values (1,'codeforces','alice')")
            binding=dict(db.execute('select * from regional_bindings').fetchone())
        calls=[]
        def page(platform,handle,number,urls):calls.append(number);return [],False
        sync=SubmissionSync(self.store,None)
        with patch('qq_cf_bot.regional_sync.fetch_page',side_effect=page),patch('qq_cf_bot.regional_sync.time.sleep'):
            sync._run(binding)
        with self.store.connect() as db:r=dict(db.execute('select * from regional_bindings').fetchone())
        self.assertEqual(calls,list(range(1,11)));self.assertEqual(r['cursor'],11);self.assertFalse(r['complete'])

    def test_vjudge_summary_fallback_keeps_history_incomplete(self):
        with self.store.connect() as db:
            db.execute("insert into regional_bindings(user_id,platform,handle) values (1,'vjudge','alice')")
            binding=dict(db.execute('select * from regional_bindings').fetchone())
        sync=SubmissionSync(self.store,None)
        with patch('qq_cf_bot.regional_sync.fetch_page',side_effect=RuntimeError('403')),patch('qq_cf_bot.regional_sync.fetch',return_value=[['QOJ','9726',1730000000000]]):
            sync._run(binding)
        self.assertTrue(self.store.progress(1)[self.pid]['code'])
        with self.store.connect() as db:r=dict(db.execute('select * from regional_bindings').fetchone())
        self.assertFalse(r['complete']);self.assertIn('AC 汇总',r['message'])


class RegionalWebTest(unittest.TestCase):
    setUp = test_webapp.WebApplicationTest.setUp
    tearDown = test_webapp.WebApplicationTest.tearDown
    def register_user(self):
        h=_Handler({'username':'alice','displayName':'Alice','password':'password123'})
        self.app.handle_post(h,'/api/auth/register')
        return h.header('Set-Cookie').split(';',1)[0],h.json()['state']['csrfToken']

    def call(self,action,payload,cookie,csrf):
        h=_Handler(payload,cookie,csrf);self.app.handle_post(h,'/api/regionals/'+action);return h

    def test_wall_auth_and_csrf(self):
        public=_Handler();self.app.handle_get(public,'/api/regional-catalog')
        self.assertEqual(public.status,200);self.assertNotIn('progress',public.json())
        private=_Handler();self.app.handle_get(private,'/api/regionals');self.assertEqual(private.status,401)
        cookie,csrf=self.register_user()
        wall=_Handler(cookie=cookie);self.app.handle_get(wall,'/api/regionals')
        self.assertEqual(wall.status,200)
        h=self.call('draft',{'problemId':'icpc-2024-杭州:A','body':'草稿','version':0},cookie,'')
        self.assertEqual(h.status,403)

    def test_chinese_required_and_draft_can_survive_unavailable_statement(self):
        cookie,csrf=self.register_user();pid='icpc-2024-杭州:A'
        h=self.call('draft',{'problemId':pid,'body':'先记下观察','version':0},cookie,csrf)
        self.assertEqual(h.status,200)
        english=ProblemStatement('x','AUS','You are given three strings. Decide whether there is a function satisfying all the following constraints.','Input consists of several test cases.','Print YES or NO for each test case.',[])
        with patch.object(self.app.regionals,'qoj_statement',side_effect=RuntimeError('offline')),patch.object(self.app.service,'fetch_statement',return_value=english):
            opened=self.call('open',{'problemId':pid},cookie,csrf)
        self.assertIsNone(opened.json()['statement'])
        self.assertEqual(opened.json()['draft']['body'],'先记下观察')
        self.assertNotIn(pid,self.app.regionals.store.wall(1)['ready'])

    def test_explicit_problem_oral_retry_and_unranked_progress(self):
        cookie,csrf=self.register_user();pid='icpc-2024-杭州:A'
        statement=ProblemStatement('x','密码函数','给出三个字符串，判断是否存在满足条件的密码函数。','输入三行字符串。','输出答案。',[])
        from qq_cf_bot.core import SubmissionOutcome
        from qq_cf_bot.models import ActiveProblem
        active=ActiveProblem(CFProblem(105657,'A','AUS',0,is_gym=True),statement,[],'2025-01-01')
        payload={'problemId':pid,'solution':'按对应字母建立并查集，判断第三串是否仍能区分。','requestId':'unique_req_1'}
        with patch.object(self.app.service.judge.__class__,'configured',new_callable=__import__('unittest').mock.PropertyMock,return_value=True),patch.object(self.app.regionals,'qoj_statement',return_value=statement),patch.object(self.app.service,'submit_solution',return_value=SubmissionOutcome(active,True,'通过')) as judge:
            first=self.call('oral',payload,cookie,csrf)
            second=self.call('oral',payload,cookie,csrf)
        self.assertEqual(first.status,200);self.assertEqual(second.status,200);self.assertEqual(judge.call_count,1)
        self.assertFalse(judge.call_args.kwargs['settle'])
        self.assertTrue(self.app.regionals.store.progress(1)[pid]['oral'])

    def qoj_oral_case(self):
        cookie,csrf=self.register_user()
        pid='ccpc-2026-长春:K'
        statement=ProblemStatement('QOJ22920','纸带染色','给定一条纸带，求满足条件的染色方案数。','输入纸带长度。','输出方案数。',[])
        with self.app.regionals.store.connect() as db:
            from qq_cf_bot.storage import _statement_to_json
            db.execute('insert into regional_statements values (?,?,?)',(pid,json.dumps(_statement_to_json(statement)),'2026-10-28'))
        self.app.service.judge.enabled=True
        self.app.service.judge.client=Mock(configured=True)
        generator=Mock(configured=True)
        self.app.service.solution_bank.solution_generator=generator
        return cookie,csrf,pid,generator

    def test_qoj_oral_uses_preset_reference_and_published_rating(self):
        cookie,csrf,pid,generator=self.qoj_oral_case()
        judge=self.app.service.judge
        judge.client.complete_json.return_value='{"accepted":true,"reason":"通过"}'
        payload={'problemId':pid,'solution':'按颜色状态动态规划。','requestId':'preset_ref_1'}
        with patch.object(judge,'judge',wraps=judge.judge) as first:
            result=self.call('oral',payload,cookie,csrf)
        self.assertEqual(result.status,200)
        self.assertTrue(result.json()['accepted'])
        generator.generate.assert_not_called()
        self.assertEqual(first.call_args.args[0].rating,1900)
        self.assertEqual(first.call_args.kwargs['solution_context'],self.app.regionals.store.editorials.content(pid))
        self.assertEqual(judge.client.complete_json.call_count,2)
        self.assertTrue(all(c.kwargs['reasoning_effort']=='high' for c in judge.client.complete_json.call_args_list))
        detail=self.app.regionals.store.detail(1,pid)
        self.assertFalse(detail['editorial']['fullViewed'])
        self.assertNotIn('solution_context',result.json())

    def test_qoj_reference_stream_failure_still_runs_oral_judge(self):
        cookie,csrf,pid,generator=self.qoj_oral_case()
        generator.generate.side_effect=RuntimeError('model API stream ended before response.completed')
        self.app.service.judge.client.complete_json.return_value='{"accepted":false,"reason":"请补充状态转移。"}'
        with patch.dict(self.app.regionals.store.editorials.entries,{},clear=True):
            result=self.call('oral',{'problemId':pid,'solution':'动态规划。','requestId':'broken_ref_1'},cookie,csrf)
        self.assertEqual(result.status,200)
        self.assertEqual(result.json()['verdict'],'ORAL_REVIEW')
        self.assertEqual(len(self.app.regionals.store.detail(1,pid)['attempts']),1)
        self.assertEqual(self.app.service.judge.client.complete_json.call_count,1)

    def test_qoj_generated_reference_is_cached_across_requests(self):
        cookie,csrf,pid,generator=self.qoj_oral_case()
        from qq_cf_bot.solution_generator import GeneratedSolution
        generator.generate.return_value=GeneratedSolution('内部参考','状态转移与正确性证明。'*20)
        self.app.service.judge.client.complete_json.return_value='{"accepted":false,"reason":"请补充证明。"}'
        with patch.dict(self.app.regionals.store.editorials.entries,{},clear=True):
            for index in range(2):
                result=self.call('oral',{'problemId':pid,'solution':'动态规划。','requestId':'cached_ref_'+str(index)},cookie,csrf)
                self.assertEqual(result.status,200)
        self.assertEqual(generator.generate.call_count,1)
        self.assertEqual(len(self.app.service.store.list_solution_references('0QOJ22920')),1)
        self.assertEqual(self.app.service.store.list_solution_references('0QOJ22921'),[])

    def test_qoj_second_judge_failure_keeps_completed_first_result(self):
        cookie,csrf,pid,generator=self.qoj_oral_case()
        self.app.service.judge.client.complete_json.side_effect=[
            '{"accepted":true,"reason":"通过"}',
            RuntimeError('model API stream ended before response.completed'),
        ]
        result=self.call('oral',{'problemId':pid,'solution':'完整解法。','requestId':'second_failed_1'},cookie,csrf)
        self.assertEqual(result.status,200)
        self.assertTrue(result.json()['accepted'])
        self.assertTrue(self.app.regionals.store.progress(1)[pid]['oral'])

    def test_qoj_judge_failure_preserves_draft_and_allows_retry(self):
        cookie,csrf,pid,generator=self.qoj_oral_case()
        self.call('draft',{'problemId':pid,'body':'我的动态规划。','version':0},cookie,csrf)
        payload={'problemId':pid,'solution':'我的动态规划。','requestId':'judge_retry_1'}
        client=self.app.service.judge.client
        client.complete_json.side_effect=RuntimeError('model API stream ended before response.completed')
        result=self.call('oral',payload,cookie,csrf)
        self.assertEqual(result.status,503)
        self.assertEqual(result.json()['error'],'judge_unavailable')
        detail=self.app.regionals.store.detail(1,pid)
        self.assertEqual(detail['draft']['body'],'我的动态规划。')
        self.assertEqual(detail['attempts'],[])
        client.complete_json.side_effect=None
        client.complete_json.return_value='{"accepted":false,"reason":"请补充证明。"}'
        result=self.call('oral',payload,cookie,csrf)
        self.assertEqual(result.status,200)
        self.assertEqual(len(self.app.regionals.store.detail(1,pid)['attempts']),1)

    def test_qoj_article_extraction_keeps_chinese_and_excludes_navigation(self):
        from qq_cf_bot.regional import RegionalApplication
        page='<nav>Login</nav><article class="uoj-article"><p>给定一个数组。</p><h3>输入格式</h3><p>输入长度。</p><h3>输出格式</h3><p>输出答案。</p></article><footer>广告</footer>'
        with patch('qq_cf_bot.regional_sync.fetch',return_value=page):
            statement=RegionalApplication.qoj_statement(9726)
        self.assertIn('给定',statement.description);self.assertNotIn('Login',statement.description);self.assertNotIn('广告',statement.description)

    def test_pdf_annotation_does_not_disguise_english_as_chinese(self):
        from types import SimpleNamespace
        from qq_cf_bot.regional import RegionalApplication
        from qq_cf_bot.core import _needs_statement_translation
        text='Given an array of integers, find the maximum possible sum over all contiguous subarrays. Input contains multiple test cases. Output one integer for each test case.'
        reader=SimpleNamespace(pages=[SimpleNamespace(extract_text=lambda **kw:text)])
        fake_pdf=SimpleNamespace(PdfReader=lambda data:reader)
        with patch.dict('sys.modules',{'pypdf':fake_pdf}),patch('qq_cf_bot.regional_sync.fetch',side_effect=[RuntimeError('404'),'<article class="uoj-article"></article><iframe src="/download.php?type=statement&id=15032"></iframe>',b'pdf']):
            s=RegionalApplication.qoj_statement(15032)
        self.assertTrue(_needs_statement_translation(s))
        self.assertIn('原始 PDF',s.background)


class RegionalQojWebTest(unittest.TestCase):
    setUp=RegionalWebTest.setUp
    tearDown=RegionalWebTest.tearDown
    register_user=RegionalWebTest.register_user
    call=RegionalWebTest.call
    def test_qoj_token_upload_requires_authorization_but_not_session(self):
        cookie,csrf=self.register_user()
        denied=self.call('qoj-authorize',{'uid':'ucup-team123'},cookie,'')
        self.assertEqual(denied.status,403)
        grant=self.call('qoj-authorize',{'uid':'ucup-team123'},cookie,csrf)
        self.assertEqual(grant.status,200)
        payload={'uid':'ucup-team123','records':[{'id':'1234','problemId':'9726','submitter':'ucup-team123','submittedAt':1720000000,'verdict':'100 ✓'}]}
        request=_Handler(payload);request.headers['Authorization']='Bearer '+grant.json()['token']
        self.app.handle_post(request,'/api/regional-qoj/import')
        self.assertEqual(request.status,200)
        self.assertEqual(request.json()['matched'],1)
        self.call('qoj-revoke',{'uid':'ucup-team123'},cookie,csrf)
        request=_Handler(payload);request.headers['Authorization']='Bearer '+grant.json()['token']
        self.app.handle_post(request,'/api/regional-qoj/import')
        self.assertEqual(request.status,401)

    def test_plugin_download_is_public_and_scoped(self):
        request=_Handler();self.app.handle_get(request,'/regional-qoj-sync.user.js')
        self.assertEqual(request.status,200)
        script=request.wfile.getvalue().decode()
        self.assertIn('// @match        https://qoj.ac/*',script)
        self.assertIn('/api/regional-qoj/import',script)
        self.assertNotIn('__SITE_JSON__',script)


class RegionalDifficultyTest(unittest.TestCase):
    setUp = RegionalWebTest.setUp
    tearDown = RegionalWebTest.tearDown
    register_user = RegionalWebTest.register_user
    call = RegionalWebTest.call

    def test_published_ratings_override_legacy_rows_and_are_public(self):
        regional = self.app.regionals
        pid = 'icpc-2025-成都:G'
        with regional.store.connect() as db:
            db.execute('insert into regional_difficulty values (?,?,?,?)', (pid, 2500, '模型旧值', '2026-10-08'))
        public = _Handler()
        self.app.handle_get(public, '/api/regional-catalog')
        self.assertEqual(public.status, 200)
        payload = public.json()
        self.assertEqual(len(payload['difficulty']), 1336)
        self.assertEqual(payload['difficulty'][pid]['rating'], 900)
        self.assertEqual(payload['difficulty'][pid]['accepted_teams'], 320)
        self.assertEqual(payload['years'], list(range(2026, 2017, -1)))
        self.assertEqual(len(payload['contests']), 112)
        self.assertNotIn('icpc-2019-上海', payload['ratingRelease']['unrated_contests'])
        self.assertIn('icpc-2019-上海:A', payload['difficulty'])
        self.assertIn('ccpc-2019-厦门', payload['ratingRelease']['unrated_contests'])
        self.assertIn('ccpc-2018-Final:A', payload['difficulty'])
        historical = payload['difficulty']['icpc-2022-香港:A']
        self.assertEqual(historical['official_teams'], 115)
        self.assertEqual(historical['accepted_teams'], 92)
        self.assertEqual(payload['ratingRelease']['contests']['icpc-2022-香港']['medal_rank_limits'],
                         {'gold': 11, 'silver': 33, 'bronze': 67})
        self.assertNotIn('progress', payload)
        self.assertEqual(regional.store.wall(1)['difficulty'], payload['difficulty'])

    def test_users_cannot_start_single_or_year_rating_jobs(self):
        cookie, csrf = self.register_user()
        for action, body in [('difficulty', {'problemId': 'icpc-2025-成都:G'}), ('difficulty-year', {'year': 2025})]:
            request = self.call(action, body, cookie, csrf)
            self.assertEqual(request.status, 403)
            self.assertEqual(request.json()['error'], 'rating_read_only')
        public = _Handler()
        self.app.handle_get(public, '/regionals')
        html = public.wfile.getvalue().decode()
        self.assertNotIn('estimateYear', html)
        self.assertNotIn('estimateDifficulty', html)
