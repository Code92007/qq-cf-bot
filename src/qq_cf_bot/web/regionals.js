"use strict";
const $ = id => document.getElementById(id);
const model = {data:null, csrf:"", user:0, detail:null, view:"union", savePromise:null, saveTimer:null, dirty:false, busy:false, preview:null, scroll:0, scrollX:0, initialized:false, pending:{}};
const esc = s => String(s ?? "").replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
function renderMath(element){
  if(window.renderMathInElement)renderMathInElement(element,{delimiters:[{left:"$$",right:"$$",display:true},{left:"$",right:"$",display:false},{left:"\\[",right:"\\]",display:true},{left:"\\(",right:"\\)",display:false}],throwOnError:false,trust:false});
}
function difficultyClass(r){return !r?"difficulty-unknown":r<1200?"difficulty-gray":r<1400?"difficulty-green":r<1600?"difficulty-cyan":r<1900?"difficulty-blue":r<2100?"difficulty-purple":r<2400?"difficulty-orange":r<2600?"difficulty-red":r<3000?"difficulty-red-dark":r<3200?"difficulty-red-legendary":"difficulty-gold";}
// Fill upward in whole-hundred steps, including the lowest score in each tier.
function difficultyFillClass(r){
  if(!Number.isFinite(r)||r<=0)return "rating-fill-0";
  const ranges=[[800,1100],[1200,1300],[1400,1500],[1600,1800],[1900,2000],[2100,2300],[2400,2500],[2600,2900],[3000,3100],[3200,3400]];
  const [lower,last]=ranges.find(([,last])=>r<last+100)||ranges[ranges.length-1];
  const steps=(last-lower)/100+1;
  const step=Math.max(1,Math.min(steps,Math.floor((r-lower)/100)+1));
  return `rating-fill-${Math.round(100*step/steps)}`;
}
function difficultyText(d){
  if(!d)return "难度未评级";
  let text=`难度 ${d.rating} · ${d.source}`;
  if(d.range)text+=`\n参考区间 ${d.range[0]}–${d.range[1]}`;
  if(d.official_teams){
    text+=`\n赛时通过 ${d.accepted_teams} / ${d.official_teams} 支正式队`;
    text+=`；金 ${d.medal_accepted.gold}/${d.medal_teams.gold} · 银 ${d.medal_accepted.silver}/${d.medal_teams.silver} · 铜 ${d.medal_accepted.bronze}/${d.medal_teams.bronze}`;
  }
  return text;
}

// Both walls use the same published final standings and current rating map.
function regionalMedalReference(contest, release, difficulty) {
  const escape = value => String(value ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
  const stats = release?.contests?.[contest.id];
  if (!stats?.medal_boundaries) return `<span class="medal-missing" title="${escape(release?.unrated_contests?.[contest.id] || '尚缺可核验奖牌终榜')}">奖牌线待核验</span>`;
  const ratings = contest.problems.map(p => difficulty?.[p.id]?.rating);
  const complete = ratings.length > 0 && ratings.every(r => Number.isFinite(r) && r > 0);
  const sorted = complete ? [...ratings].sort((a,b) => a-b) : [];
  const threshold = count => count > ratings.length ? '题数不可达' : `${count}题 · ${complete ? sorted[count-1] : '未评级'}`;
  const groups = stats.medal_reference_groups?.length > 1 ? stats.medal_reference_groups : [stats];
  return groups.map(group => `${groups.length > 1 ? `<small class="medal-group">${escape(group.label.replace(/组$/, ''))}组</small>` : ''}<div class="medal-grid">${['gold','silver','bronze'].map((medal, i) => {
    const boundary = group.medal_boundaries[medal];
    const safe = group.medal_safety?.[medal]?.safe_solved;
    const higher = ['gold','silver','bronze'].slice(0,i).find(key => {
      const count = group.medal_safety?.[key]?.safe_solved;
      return Number.isInteger(safe) && Number.isInteger(count) && safe >= count;
    });
    const speedText = threshold(boundary.last_solved);
    const safeText = higher ? '—' : Number.isInteger(safe) ? threshold(safe) : '待核验';
    const safeNote = higher ? `无独立稳${['金','银','铜'][i]}档，达到该题数已稳${{gold:'金',silver:'银'}[higher]}` : '超过本场终榜所有低于该档奖牌的正式队题数';
    const title = `${['金','银','铜'][i]}牌或更好。手速线：${speedText}，末位罚时 ${boundary.last_penalty_minutes} 分钟，同题数仍需比较罚时。稳牌线：${safeText}，${safeNote}。Rating 为从易到难完成对应题数时的最低最高难度，非任意一道题达标即可获牌。`;
    return `<span class="medal-label medal-${medal}">${['金','银','铜'][i]}</span><span title="${escape(title)}">${escape(speedText)}</span><span title="${escape(title)}">${escape(safeText)}</span>`;
  }).join('')}</div>`).join('');
}


const EMPTY = {oral:false,code:false,attempted:false,oralAttempted:false,draft:false};
function message(text="") { $("notice").textContent=text; }
async function request(path, body) {
  const options = {credentials:"same-origin",cache:"no-store"};
  if (body !== undefined) Object.assign(options,{method:"POST",headers:{"Content-Type":"application/json","X-CSRF-Token":model.csrf},body:JSON.stringify(body)});
  const r=await fetch(path,options), data=await r.json();
  if(!r.ok){const e=new Error(data.message || "请求失败");e.status=r.status;e.code=data.error;throw e;}
  return data;
}
const post = (action,body={}) => request("/api/regionals/"+action,body);
function localGet(key){try{return localStorage.getItem(key);}catch(_){return null;}}
function localSet(key,value){try{localStorage.setItem(key,value);}catch(_){}}
function draftKey(pid){return `regional-draft:${model.user}:${pid}`;}
function completed(p){return Boolean(model.view==="oral"?p.oral:model.view==="code"?p.code:p.oral||p.code||p.onsite);}
function attempted(p){return model.view==="oral"?p.oralAttempted:model.view==="code"?p.attempted:p.attempted||p.oralAttempted;}
function visible(p){return $("filter").value==="all" || ($("filter").value==="unfinished"&&!completed(p)) || ($("filter").value==="draft"&&p.draft) || ($("filter").value==="oralOnly"&&p.oral&&!p.code);}
function persistFilters(){localSet(`regional-filters:${model.user}`,JSON.stringify({series:$("series").value,search:$("search").value,filter:$("filter").value,view:model.view,order:$("problemOrder").value,medals:$("medalReferenceToggle").checked}));}
function regionalSourceLinks(problem,contest){
  const links=(problem.aliases||[]).flatMap(key=>{
    const [oj,id]=key.split(':');
    if(oj==="codeforces"&&problem.cf_contest_id)return [{url:`https://codeforces.com/gym/${problem.cf_contest_id}/problem/${problem.index}`,label:"Codeforces 原题"}];
    if(oj==="qoj")return [{url:contest?.problem_access==="login_required"&&contest.qoj_contest_id?`https://qoj.ac/contest/${contest.qoj_contest_id}/problem/${id}`:`https://qoj.ac/problem/${id}`,label:"QOJ 原题"}];
    return [];
  });
  if(contest?.source_url)links.push({url:contest.source_url,label:contest.source_label||"比赛题单"});
  links.push(...(contest?.source_links||[]));
  const seen=new Set();
  return links.filter(link=>{if(seen.has(link.url))return false;seen.add(link.url);return true;}).map(link=>`<a href="${esc(link.url)}" target="_blank" rel="noopener noreferrer">${esc(link.label)} ↗</a>`).join(" ");
}
function problemDifficulty(p){return model.data.difficulty?.[p.id] || (p.difficulty?{rating:p.difficulty,source:p.difficulty_source}:null);}
function orderedProblems(contest){
  const rating = p => {const value=problemDifficulty(p)?.rating;return Number.isFinite(value)&&value>0?value:Infinity;};
  const byIndex = (a,b) => String(a.index).localeCompare(String(b.index),"en",{numeric:true});
  return [...contest.problems].sort((a,b)=>($("problemOrder").value==="rating" ? rating(a)-rating(b) : 0)||byIndex(a,b));
}
function renderWall(){
  if(!model.data)return;
  const rows=model.data.contests.filter(c=>(!$("year").value||c.year===Number($("year").value))&&($("series").value==="all"||c.series===$("series").value)&&(!$("search").value||c.name.toLowerCase().includes($("search").value.toLowerCase())));
  const showMedals=$("medalReferenceToggle").checked;
  $("medalHelp").hidden=!showMedals;
  const medalHead=showMedals?'<th class="medal-reference" scope="col">奖牌参考<small>手速线 / 稳牌线（题数 · Rating）</small></th>':"";
  const max=Math.max(1,...rows.map(c=>c.problems.length));
  $("wallColumns").innerHTML=`<col class="contest-column">${showMedals?'<col class="medal-column">':""}<col class="progress-column">${'<col class="problem-column">'.repeat(max)}`;
  $("wall").querySelector("thead").innerHTML=`<tr><th scope="col">比赛 / 赛站</th>${medalHead}<th scope="col">我的进度</th>${Array.from({length:max},(_,i)=>`<th scope="col">${$("problemOrder").value==="rating"?i+1:String.fromCharCode(65+i)}</th>`).join("")}</tr>`;
  let done=0,total=0;
  $("wall").querySelector("tbody").innerHTML=rows.map(c=>{
    let solved=0,tries=0;
    const cells=orderedProblems(c).map(p=>{
      const status=model.data.progress[p.id]||EMPTY,ok=completed(status),tried=attempted(status),show=visible(status);
      solved+=Number(ok);tries+=Number(tried||(model.view!=="code"&&status.draft));
      const marks=model.view==="oral"?(status.oral?"口":status.draft?"草稿":status.oralAttempted?"需修改":"") :model.view==="code"?(status.code?"AC":status.attempted?(status.verdict||"已提交"):"") :[status.oral?"口":"",status.code?"码":"",status.onsite?"现":""].filter(Boolean).join("")||(status.draft?"草稿":tried?"尝试":"");
      const diff=problemDifficulty(p);
      const title=`${difficultyText(diff)}\n${c.name} ${p.index} · ${p.name}\n口胡：${status.oral?"通过":status.oralAttempted?"已尝试":"未通过"}；代码：${status.code?"AC":status.attempted?(status.verdict||"提交过"):"未提交"}${status.onsite?"；现场所在队伍通过":""}${status.wallTeam?"；含绑定团队线上通过":""}${status.validation?"；含题解验证提交，不计个人进度":""}${status.draft?"；有草稿":""}${p.unmapped?"；平台题号待核验":""}`;
      return `<td><button class="tile ${difficultyClass(diff?.rating)} ${ok?"done":status.draft&&model.view!=="code"?"draft":tried?"tried":""} ${show?"":"filtered"} ${p.unmapped?"unmapped":""}" data-problem="${esc(p.id)}" title="${esc(title)}" aria-label="${esc(title)}"><i class="rating-circle ${difficultyFillClass(diff?.rating)}" aria-hidden="true"></i>${esc(p.index)}<span class="tile-rating" aria-hidden="true">${diff?esc(diff.rating):"—"}</span><span class="tile-mark" aria-hidden="true">${esc(marks)}</span></button></td>`;
    }).join("");
    done+=solved;total+=c.problems.length;
    const editorial=model.data.editorialContests?.[c.id];
    const download=editorial?.ready?`<a class="editorial-download" href="/api/regionals/editorials.md?contest=${encodeURIComponent(c.id)}" download title="下载 ${esc(c.name)} 的详细题解，按原题号排列">下载题解 Markdown · ${editorial.ready}/${editorial.total}</a>`:'<span class="editorial-pending">题解待补</span>';
    return `<tr><th scope="row"><a class="site-name" href="${esc(c.source_url)}" target="_blank" rel="noopener noreferrer"><span class="series-badge">${esc(c.series)}</span>${esc(c.year)} · ${esc(c.site)}${c.stage==="final"?"":"站"}</a>${download}</th>${showMedals?`<td class="medal-reference">${regionalMedalReference(c,model.data.ratingRelease,model.data.difficulty)}</td>`:""}<td class="progress-cell">${c.catalog_status==="pending_problem_list"?"题单待核验":model.view==="code"?`AC ${solved} / ${c.problems.length}<br>提交过 ${tries}`:`完成 ${solved} / ${c.problems.length}<br>尝试过 ${tries}`}</td>${cells}${"<td></td>".repeat(max-c.problems.length)}</tr>`;
  }).join("")||`<tr><td colspan="${max+2+Number(showMedals)}">没有匹配的比赛，试试其他年份或赛站。</td></tr>`;
  $("summary").textContent=`${rows.length} 场比赛 · ${model.user?`${done} / ${total} 题完成`:`${total} 题已收录`}`;
  $("coverage").textContent=`目录核验于 ${model.data.verifiedAt||"—"}。来源：Codeforces、QOJ 等公开目录；虚线题格表示平台映射待核验。账号历史未回填完时，未着色不代表从未做过。题解验证提交保留记录，不计个人进度。`;
  document.querySelectorAll("[data-view]").forEach(b=>{b.classList.toggle("selected",b.dataset.view===model.view);b.setAttribute("aria-pressed",String(b.dataset.view===model.view));});
  renderDifficultyProgress();
  persistFilters();
}
function renderRecords(){
  const w=model.data.ojWall||{};
  if($("wallConnectionStatus"))$("wallConnectionStatus").textContent=!w.configured?"管理员尚未启用联动":!w.connected?"尚未关联":`已关联 · ${new Date(w.lastSync*1000).toLocaleString()}${w.stale?" · 缓存过期，等待重新核验":""}${w.error?" · "+w.error:""}`;
  $("qojAccounts").innerHTML=(model.data.qojAccounts||[]).map(a=>`<div class="binding"><strong>QOJ · ${esc(a.uid)}</strong><small>${a.last_sync?"最近收到记录 · "+esc(new Date(a.last_sync).toLocaleString()):"已连接，请在 QOJ 插件中点击同步"}</small><button data-qoj-revoke="${esc(a.uid)}">断开授权</button></div>`).join("")||'<p class="muted small">尚未连接 QOJ 个人或团队账号。</p>';
  const names={codeforces:"Codeforces",vjudge:"VJudge",nowcoder:"牛客"},statuses={queued:"排队中",running:"同步中",idle:"已同步",failed:"同步失败"};
  $("bindings").innerHTML=(model.data.bindings||[]).map(b=>`<div class="binding"><strong>${esc(names[b.platform]||b.platform)} · ${esc(b.handle)}</strong><small>${esc(statuses[b.status]||b.status)} · ${esc(b.message)}${b.last_sync?` · ${esc(new Date(b.last_sync*1000).toLocaleString())}`:""}${b.complete?"":" · 历史未完成"}</small><button data-sync="${b.id}" ${["queued","running"].includes(b.status)?"disabled":""}>同步 / 继续回填</button><button data-unbind="${b.id}">解绑</button></div>`).join("")||'<p class="muted small">尚未绑定账号。绑定后会同步公开提交记录。</p>';
  $("batches").innerHTML=(model.data.imports||[]).map(b=>{const s=JSON.parse(b.summary);return `<div class="batch"><span>导入 ${s.valid} 条 · ${esc(new Date(b.created_at).toLocaleString())}</span><button data-revoke="${esc(b.id)}">撤销此批导入</button></div>`;}).join("");
}
async function refresh(){
  const data=await request("/api/regionals");
  model.data=data;model.csrf=data.csrfToken;model.user=data.user.id;
  $("userName").textContent=data.user.displayName;
  $("privateRecords").hidden=false;
  $("resume").hidden=!data.lastProblem;
  if(model.initialized)renderWall();renderRecords();renderQojAuthorization();
}
async function boot(){
  try{await refresh();}catch(e){
    if(e.status!==401){message(e.message);return;}
    model.data=await request("/api/regional-catalog");model.data.progress={};model.user=0;
    $("loginRequired").hidden=false;$("recordsPanel").hidden=true;
  }
  $("year").innerHTML=model.data.years.map(y=>`<option>${y}</option>`).join("");
  let saved={};try{saved=JSON.parse(localGet(`regional-filters:${model.user}`)||"{}");}catch(_){}
  // Every visit starts at 2026, even if an older year was saved previously.
  $("year").value=String(model.data.years.includes(2026)?2026:model.data.years[0]??"");
  for(const id of ["series","filter","search"]){if(saved[id]!==undefined)$(id).value=saved[id];}
  $("medalReferenceToggle").checked=saved.medals!==false;
  if(["oral","code","union"].includes(saved.view))model.view=saved.view;
  if(["index","rating"].includes(saved.order))$("problemOrder").value=saved.order;
  model.initialized=true;renderWall();renderQojAuthorization();
  const hash=decodeURIComponent(location.hash.slice(1));
  if(hash&&model.user&&model.data.contests.some(c=>c.problems.some(p=>p.id===hash)))await openProblem(hash);
}
async function run(task){
  if(model.busy)return;
  model.busy=true;message();
  const buttons=[...document.querySelectorAll('button:not(:disabled)')];buttons.forEach(b=>b.disabled=true);
  try{await task();}catch(e){message(e.message);}finally{model.busy=false;buttons.filter(b=>b.isConnected).forEach(b=>b.disabled=false);renderRecords();renderDifficultyProgress();updateAvailability();updateEditorialAvailability();}
}
function updateAvailability(){if(!model.detail)return;$("submitOral").disabled=model.busy||!model.detail.statement||!model.data.oralJudge;$("submitCode").disabled=model.busy||!model.detail.statement||!model.data.codeJudge||!model.detail.problem.cf_contest_id;}
async function openProblem(pid,prepareStatement=false){
  if(!model.user){message("请先登录本站，再开始口胡。比赛目录仍可浏览。");$("loginRequired").scrollIntoView({behavior:"smooth"});return;}
  await saveDraft();
  if(!$("wallView").hidden){model.scroll=document.querySelector('.table-wrap').scrollTop;model.scrollX=document.querySelector('.table-wrap').scrollLeft;}
  const prepare=prepareStatement||!model.data.editorialReady?.includes(pid);
  message(prepare?"正在准备中文题面，首次打开可能需要一点时间…":"正在打开题目…");
  const d=await post("open",{problemId:pid,prepareStatement:prepare});
  model.detail=d;model.dirty=false;resetEditorial();
  $("oralText").value=d.draft.body;$("codeText").value="";$("oralResult").textContent="";
  let recovery=null;try{recovery=JSON.parse(localGet(draftKey(pid))||"null");}catch(_){}
  if(recovery&&recovery.body!==d.draft.body&&recovery.dirty){$("oralText").value=recovery.body;model.dirty=true;message("已恢复本机尚未同步的草稿。服务器版本仍保留；如有冲突请复制后合并。");}else message();
  const contest=model.data.contests.find(c=>c.id===d.problem.contest);
  $("practiceContest").textContent=contest.name;
  const diff=model.data.difficulty?.[pid];$("difficultyStatus").textContent=difficultyText(diff);
  $("problemTitle").textContent=`${d.problem.index} · ${d.title&&d.title!=="区域赛题目"?d.title:d.problem.name}`;
  $("problemNav").innerHTML=contest.problems.map(p=>`<button data-problem="${esc(p.id)}" class="${p.id===pid?"selected":""}">${esc(p.index)}</button>`).join("");
  const s=d.statement;
  $("statementBody").innerHTML=s?`${s.description}${s.input?`<h3>输入格式</h3>${s.input}`:""}${s.output?`<h3>输出格式</h3>${s.output}`:""}${s.samples.map((sample,i)=>`<h3>样例 ${i+1}</h3><pre>${esc(sample.input)}</pre><pre>${esc(sample.output)}</pre>`).join("")}${s.hint?`<h3>样例说明</h3>${s.hint}`:""}`:`<p>${esc(d.statementError)}</p>`;
  renderMath($("statementBody"));
  $("sourceLinks").innerHTML=regionalSourceLinks(d.problem,contest);
  if(diff?.standings_url)$("sourceLinks").innerHTML+=` <a href="${esc(diff.standings_url)}" target="_blank" rel="noopener noreferrer">赛时榜单 ↗</a>`;
  $("attempts").innerHTML=d.attempts.map(a=>`<div class="attempt"><strong>${esc(a.verdict)}</strong> <small class="muted">${esc(new Date(a.created_at).toLocaleString())}</small><p>${esc(a.reason)}</p><details><summary>查看当时的${a.kind==="oral"?"做法":"代码"}</summary><pre>${esc(a.body)}</pre></details></div>`).join("")+d.evidence.map(e=>`<div class="attempt"><strong>${esc(e.verdict)}</strong> · ${esc(e.platform)} · ${esc(e.handle)}<br><small class="muted">${e.submitted_at?esc(new Date(e.submitted_at*1000).toLocaleString()):"时间未知"} · ${e.origin.startsWith("import:")?"导入记录":"账号同步"}${e.purpose==="editorial_validation"?' · <strong>题解验证，不计个人进度</strong>':""}${e.submissionId?` · <a href="https://qoj.ac/submission/${encodeURIComponent(e.submissionId)}" target="_blank" rel="noopener noreferrer">#${esc(e.submissionId)}</a>`:""}</small></div>`).join("");
  if(!d.attempts.length&&!d.evidence.length)$("attempts").textContent="还没有练习记录。";
  $("saveStatus").textContent=model.dirty?"本机恢复，尚未同步":d.draft.updated_at?"草稿已保存":"自动保存";
  $("wallView").hidden=true;$("practiceView").hidden=false;$("resume").hidden=true;
  history.replaceState(null,"",'#'+encodeURIComponent(pid));updateAvailability();updateEditorialAvailability();window.scrollTo(0,0);
}
function resetEditorial(){
  $("editorialPanel").hidden=true;$("editorialBody").replaceChildren();$("editorialSource").replaceChildren();
  updateEditorialAvailability();
}
function updateEditorialAvailability(){
  const e=model.detail?.editorial;
  if(!e)return;
  $("editorialStatus").textContent=e.available?`详细题解已预置${e.fullViewed?" · 已看过完整题解":e.hintLevel?` · 已用 ${e.hintLevel} 条提示`:" · 尚未展开"}`:e.message;
  for(const id of ["editorialLearning","editorialHint","editorialFull"])$(id).disabled=model.busy||!e.available;
  $("editorialHint").textContent=e.hintLevel>=e.hintCount?"回看全部提示":`查看提示 ${(e.hintLevel||0)+1}`;
}
async function revealEditorial(view){
  const pid=model.detail.problem.id,e=model.detail.editorial;
  const level=Math.min((e.hintLevel||0)+1,e.hintCount);
  const d=await post("editorial",{problemId:pid,view,level});
  if(model.detail?.problem.id!==pid)return;
  if(view==="full")e.fullViewed=true;
  if(view==="hint")e.hintLevel=level;
  $("editorialTitle").textContent=`${model.detail.problem.index} · ${{learning:"先学什么",hint:"渐进提示",full:"详细题解"}[view]}`;
  $("editorialBody").innerHTML=view==="hint"?d.hints.map((h,i)=>`<section><h3>提示 ${i+1}</h3><p>${esc(h)}</p></section>`).join(""):d.html;
  renderMath($("editorialBody"));
  const location=d.pages.length ? ` · PDF 第 ${esc(d.pages.join("、"))} 页` : " · 按题面独立推导";
  $("editorialSource").innerHTML=`依据 <a href="${esc(d.source.url)}" target="_blank" rel="noopener noreferrer">${esc(d.source.title)}</a> · ${esc(d.source.author)}${location}<br>${esc(d.validation)}`;
  $("editorialPanel").hidden=false;updateEditorialAvailability();
  $("editorialPanel").scrollIntoView({behavior:"smooth",block:"start"});
}

async function saveDraft(){
  clearTimeout(model.saveTimer);
  if(model.savePromise){await model.savePromise;if(model.dirty)return saveDraft();return;}
  if(!model.detail||!model.dirty)return;
  const pid=model.detail.problem.id,body=$("oralText").value,version=model.detail.draft.version;
  $("saveStatus").textContent="正在保存…";
  model.savePromise=(async()=>{
    try{const r=await post("draft",{problemId:pid,body,version});model.detail.draft.version=r.version;model.detail.draft.body=body;model.dirty=$("oralText").value!==body;localSet(draftKey(pid),JSON.stringify({body:$("oralText").value,dirty:model.dirty}));$("saveStatus").textContent=model.dirty?"仍有修改待保存":"已保存 · "+new Date(r.updatedAt).toLocaleTimeString();}
    catch(e){$("saveStatus").textContent="未同步 · 本机已保留";throw e;}
    finally{model.savePromise=null;}
  })();return model.savePromise;
}
async function back(){await saveDraft();model.detail=null;$("practiceView").hidden=true;$("wallView").hidden=false;history.replaceState(null,"",location.pathname);await refresh();document.querySelector('.table-wrap').scrollTop=model.scroll;document.querySelector('.table-wrap').scrollLeft=model.scrollX;}
async function submit(kind){
  await saveDraft();const pid=model.detail.problem.id;
  const payload={problemId:pid,requestId:crypto.randomUUID?crypto.randomUUID():Date.now()+"_"+Math.random().toString(36).slice(2)};
  if(kind==="oral")payload.solution=$("oralText").value;else Object.assign(payload,{source:$("codeText").value,language:$("language").value});
  message(kind==="oral"?"正在审核做法…":"正在提交代码判定…");
  const key=JSON.stringify([pid,kind,payload.solution,payload.source,payload.language]);
  if(model.pending[key])payload.requestId=model.pending[key];else model.pending[key]=payload.requestId;
  const result=await post(kind,payload);delete model.pending[key];
  const outcome=`${result.verdict} · ${result.reason}`;
  await refresh();await openProblem(pid);$("oralResult").textContent=outcome;
}
document.addEventListener("DOMContentLoaded",()=>{
  boot().catch(e=>message(e.message));
  $("editorialLearning").addEventListener("click",()=>run(()=>revealEditorial("learning")));
  $("editorialHint").addEventListener("click",()=>run(()=>revealEditorial("hint")));
  $("editorialFull").addEventListener("click",()=>run(()=>revealEditorial("full")));
  $("editorialClose").addEventListener("click",()=>{$("editorialPanel").hidden=true;$("editorialBody").replaceChildren();$("editorialFull").focus();});
  ["year","series","filter","problemOrder","medalReferenceToggle"].forEach(id=>$(id).addEventListener("change",renderWall));$("search").addEventListener("input",renderWall);
  document.querySelectorAll('[data-view]').forEach(b=>b.addEventListener("click",()=>{model.view=b.dataset.view;renderWall();}));
  document.addEventListener("click",e=>{const b=e.target.closest('button[data-problem]');if(b)run(()=>openProblem(b.dataset.problem));});
  $("resume").addEventListener("click",()=>run(()=>openProblem(model.data.lastProblem)));
  $("back").addEventListener("click",()=>run(back));$("retry").addEventListener("click",()=>run(()=>openProblem(model.detail.problem.id,true)));
  $("saveDraft").addEventListener("click",()=>run(saveDraft));$("submitOral").addEventListener("click",()=>run(()=>submit('oral')));$("submitCode").addEventListener("click",()=>run(()=>submit('code')));
  $("oralText").addEventListener("input",()=>{if(!model.detail)return;model.dirty=true;$("saveStatus").textContent="尚未同步 · 本机已保留";localSet(draftKey(model.detail.problem.id),JSON.stringify({body:$("oralText").value,dirty:true}));clearTimeout(model.saveTimer);model.saveTimer=setTimeout(()=>saveDraft().catch(e=>message(e.message)),900);});
  window.addEventListener("beforeunload",e=>{if(model.dirty){e.preventDefault();e.returnValue="";}});
  $("wallConnectForm").addEventListener("submit",e=>{e.preventDefault();const form=e.currentTarget;run(async()=>{await post("wall-connect",{token:new FormData(form).get("token")});form.reset();await refresh();message("已关联 OJ Wall，现场通过计入综合视角。");});});
  $("wallSync").addEventListener("click",()=>run(async()=>{await post("wall-sync");message("已安排后台更新。");}));
  $("wallDisconnect").addEventListener("click",()=>run(async()=>{await post("wall-disconnect");await refresh();}));
  $("bindForm").addEventListener("submit",e=>{e.preventDefault();const f=new FormData(e.currentTarget);run(async()=>{await post('bind',{platform:f.get('platform'),handle:f.get('handle')});await refresh();});});
  $("bindings").addEventListener("click",e=>{const b=e.target.closest('button');if(!b)return;run(async()=>{if(b.dataset.sync)await post('sync',{bindingId:Number(b.dataset.sync)});if(b.dataset.unbind)await post('unbind',{bindingId:Number(b.dataset.unbind)});await refresh();});});
  $("qojAuthorize").addEventListener("click",()=>run(authorizeQoj));
  $("qojAccounts").addEventListener("click",e=>{const b=e.target.closest("[data-qoj-revoke]");if(b)run(async()=>{await post("qoj-revoke",{uid:b.dataset.qojRevoke});await refresh();message("授权已断开，已有记录和口胡草稿保留。");});});
  $("batches").addEventListener("click",e=>{const b=e.target.closest('[data-revoke]');if(b)run(async()=>{await post('import-revoke',{token:b.dataset.revoke});await refresh();});});
  setInterval(()=>{if(!model.user||model.busy||document.hidden)return;const syncing=(model.data.bindings||[]).some(b=>['queued','running'].includes(b.status));const due=(model.data.bindings||[]).some(b=>b.status==='idle'&&Date.now()/1000-b.last_sync>(b.complete?900:120));const qojDue=(model.data.qojAccounts||[]).length&&!model.detail&&Date.now()-(model.qojPollAt||0)>15000;if(qojDue)model.qojPollAt=Date.now();if(syncing||due||qojDue||model.data.ojWall?.connected)refresh().catch(e=>message(e.message));},5000);
});

function qojAuthParams(){
  const p=new URLSearchParams(location.search),uid=p.get('uid')||'',nonce=p.get('nonce')||'';
  return p.has('qojAuthorize')&&/^[A-Za-z0-9_-]{1,64}$/.test(uid)&&/^[A-Za-z0-9_-]{16,100}$/.test(nonce)?{uid,nonce}:null;
}
function renderQojAuthorization(){
  const auth=qojAuthParams();if(!auth)return;
  if(!model.user){document.querySelector('#loginRequired a').href='/?next=regionals&qojReturn='+encodeURIComponent(location.pathname+location.search);return;}
  $('recordsPanel').open=true;$('qojAuthorization').hidden=false;
  $('qojAuthorizeText').textContent=`将 QOJ 账号「${auth.uid}」的提交记录同步到本站用户「${model.data.user.displayName}」。如果是团队账号，其 AC 将计入你的代码进度。仅在确认此账号属于你或你的团队时连接。`;
}
async function authorizeQoj(){
  const auth=qojAuthParams();if(!auth||!window.opener)throw new Error('请从 QOJ 插件重新发起连接。');
  const result=await post('qoj-authorize',{uid:auth.uid});
  window.opener.postMessage({type:'regional-qoj-authorized',uid:auth.uid,nonce:auth.nonce,token:result.token},'https://qoj.ac');
  history.replaceState(null,'',location.pathname);$('qojAuthorization').hidden=true;
  await refresh();message('已连接，请回到 QOJ 页面点击插件的「同步」。');
}

function renderDifficultyProgress(){
  const ps=model.data.contests.filter(c=>c.year===Number($('year').value)).flatMap(c=>c.problems);
  const count=ps.filter(p=>model.data.difficulty?.[p.id]||p.difficulty).length;
  const missing=ps.length-count;
  $('ratingProgress').textContent=`本年已评级 ${count} / ${ps.length}；按正式队赛时通过数与金银铜牌通过比例校准，非官方 Rating。${missing?` 其余 ${missing} 题尚缺完整校准依据，暂未评级。`:''}`;
}
