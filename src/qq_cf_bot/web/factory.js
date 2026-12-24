"use strict";
const $ = (id) => document.getElementById(id);
const factory = { data: null, csrf: "", user: null, profile: null, profileDirty: false, document: null, dirty: false, images: [], job: null, poll: null, previewSequence: 0, exporting: false, snapshotSkill: "" };
const inputs = ["problemTitle", "statement", "reference", "requirements", "skillSelect"];
let previewTimer;

function notice(message, error = false) { $("notice").textContent = message; $("notice").classList.toggle("error", error); }
async function api(path, payload, binary = false) {
  const response = await fetch(path, payload === undefined ? { credentials: "same-origin" } : { method: "POST", credentials: "same-origin", headers: { "Content-Type": "application/json", "X-CSRF-Token": factory.csrf }, body: JSON.stringify(payload) });
  if (!response.ok) { const body = await response.json().catch(() => ({})); throw new Error(body.message || `请求失败（${response.status}）`); }
  return binary ? response.blob() : response.json();
}
function guarded(fn) { return async (...args) => { try { await fn(...args); } catch (error) { notice(error.message, true); } }; }
function tab(name) {
  document.querySelectorAll("[data-tab]").forEach((button) => { if (button.dataset.tab === name) button.setAttribute("aria-current", "page"); else button.removeAttribute("aria-current"); });
  ["workbench", "skills", "history"].forEach((key) => { $(`${key}Panel`).hidden = key !== name; });
  if (name === "history") renderHistory();
}
function draftKey() { return `cf-factory-draft-${factory.user.id}`; }
function storeDraft() {
  if (!factory.user) return;
  try { localStorage.setItem(draftKey(), JSON.stringify({ inputs: Object.fromEntries(inputs.map((key) => [key, $(key).value])), document: factory.document ? { ...factory.document, title: $("documentTitle").value, markdown: $("markdownSource").value } : null, dirty: factory.dirty, snapshotSkill: factory.snapshotSkill })); } catch (_) { $("saveStatus").textContent = "浏览器草稿空间不足，请保存修改"; }
}
function restoreDraft() {
  try {
    const saved = JSON.parse(localStorage.getItem(draftKey()) || "null");
    if (!saved) return;
    factory.snapshotSkill = saved.snapshotSkill || "";
    renderSkillOptions();
    inputs.forEach((key) => { if (saved.inputs?.[key] !== undefined) $(key).value = saved.inputs[key]; });
    if (saved.document && factory.data.documents.some((item) => item.id === saved.document.id)) { setDocument(saved.document); factory.dirty = !!saved.dirty; $("saveStatus").textContent = factory.dirty ? "有未保存的修改" : "已保存"; }
  } catch (_) { /* A corrupt local draft must not prevent loading server history. */ }
}
async function refresh() { factory.data = await api("/api/factory"); renderSkillOptions(); renderProfiles(); renderHistory(); }
function renderSkillOptions() {
  const current = $("skillSelect").value;
  $("skillSelect").replaceChildren(new Option("通用题解风格", "default"));
  factory.data.profiles.forEach((profile) => { if (profile.skill) $("skillSelect").add(new Option(profile.name, String(profile.id))); });
  if (factory.snapshotSkill) $("skillSelect").add(new Option("这篇历史题解的 Skill", "snapshot"));
  if ([...$("skillSelect").options].some((option) => option.value === current)) $("skillSelect").value = current;
}
function activeSkill() { return $("skillSelect").value === "snapshot" ? factory.snapshotSkill : factory.data.profiles.find((profile) => String(profile.id) === $("skillSelect").value)?.skill || factory.data.defaultSkill; }
function renderProfiles() {
  $("profileList").replaceChildren();
  factory.data.profiles.forEach((profile) => { const button = document.createElement("button"); button.type = "button"; button.textContent = profile.name; button.classList.toggle("selected", factory.profile?.id === profile.id); button.addEventListener("click", () => { if (!factory.profileDirty || confirm("当前风格有未保存的修改，放弃这些修改并切换吗？")) loadProfile(profile); }); $("profileList").append(button); });
}
function loadProfile(profile = null) {
  factory.profile = profile; factory.profileDirty = false;
  $("profileName").value = profile?.name || ""; $("editorialSamples").value = profile?.editorials || ""; $("codeSamples").value = profile?.codes || ""; $("skillText").value = profile?.skill || "";
  $("deleteProfile").hidden = !profile; $("profileStatus").textContent = profile ? "已保存" : "新风格"; renderProfiles();
}
async function saveProfile() {
  if (!$("profileForm").reportValidity()) throw new Error("请填写风格名称。");
  const profile = await api("/api/factory/save-profile", { id: factory.profile?.id, version: factory.profile?.version, name: $("profileName").value, editorials: $("editorialSamples").value, codes: $("codeSamples").value, skill: $("skillText").value });
  factory.profile = profile; factory.profileDirty = false; await refresh(); $("deleteProfile").hidden = false; $("profileStatus").textContent = "已保存"; renderProfiles(); return profile;
}
function filename(extension) { return ($("documentTitle").value || "题解").replace(/[\\/:*?"<>|\x00-\x1f]/g, "_").slice(0, 100) + "." + extension; }
function download(blob, name) { const url = URL.createObjectURL(blob); const a = document.createElement("a"); a.href = url; a.download = name; document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(url), 30000); }
async function preview() {
  const source = $("markdownSource").value; const sequence = ++factory.previewSequence;
  if (!source) { $("markdownPreview").replaceChildren(); return; }
  const result = await api("/api/factory/preview", { markdown: source });
  if (sequence !== factory.previewSequence) return;
  $("markdownPreview").innerHTML = result.html;
  if (window.renderMathInElement) renderMathInElement($("markdownPreview"), { delimiters: [{ left: "$$", right: "$$", display: true }, { left: "$", right: "$", display: false }, { left: "\\[", right: "\\]", display: true }, { left: "\\(", right: "\\)", display: false }], throwOnError: false, trust: false });
}
function setDocument(document) {
  factory.document = document; factory.dirty = false;
  $("documentTitle").disabled = false; $("documentTitle").value = document.title; $("markdownSource").value = document.markdown;
  $("outputEmpty").hidden = true; $("outputContent").hidden = false; $("saveStatus").textContent = "已保存";
  ["saveDocument", "copyMarkdown", "downloadMarkdown", "downloadImage", "downloadPdf"].forEach((id) => { $(id).disabled = false; });
  $("wordCount").textContent = `${document.markdown.length.toLocaleString()} 字符`; guarded(preview)();
}
async function openDocument(id, restoreInput = true) {
  if (factory.dirty) await saveDocument();
  const document = await api(`/api/factory/document?id=${id}`); setDocument(document);
  if (restoreInput) { $("problemTitle").value = document.title; $("statement").value = document.statement; $("reference").value = document.reference; factory.images = []; renderImages(); factory.snapshotSkill = document.skill; renderSkillOptions(); $("skillSelect").value = "snapshot"; }
  storeDraft(); tab("workbench");
}
async function saveDocument() {
  if (!factory.document) return;
  const title = $("documentTitle").value; const markdown = $("markdownSource").value;
  const saved = await api("/api/factory/save-document", { id: factory.document.id, version: factory.document.version, title, markdown });
  factory.document = saved;
  factory.dirty = $("documentTitle").value !== title || $("markdownSource").value !== markdown;
  $("saveStatus").textContent = factory.dirty ? "有未保存的修改" : "已保存";
  storeDraft(); await refresh();
}
function renderHistory() {
  const query = $("historySearch").value.trim().toLowerCase(); const records = factory.data.documents.filter((item) => item.title.toLowerCase().includes(query));
  $("historyCount").textContent = factory.data.documents.length; $("historyList").replaceChildren(); $("historyEmpty").hidden = records.length > 0;
  $("historyEmpty").textContent = query ? "没有匹配的题解。" : "还没有生成记录，去写下第一篇题解吧。";
  records.forEach((record) => {
    const row = document.createElement("div"); row.className = "factory-history-row";
    const info = document.createElement("div"); const title = document.createElement("h3"); title.textContent = record.title; const date = document.createElement("time"); date.dateTime = record.updated_at; date.textContent = `更新于 ${new Date(record.updated_at).toLocaleString("zh-CN")}`; info.append(title, date);
    const actions = document.createElement("div"); const open = document.createElement("button"); open.type = "button"; open.className = "quiet"; open.textContent = "打开 ↗"; open.addEventListener("click", guarded(() => openDocument(record.id)));
    const remove = document.createElement("button"); remove.type = "button"; remove.className = "danger-quiet"; remove.textContent = "删除"; remove.addEventListener("click", guarded(async () => {
      if (!confirm(`删除「${record.title}」？此操作会移除保存的题解。`)) return;
      await api("/api/factory/delete-document", { id: record.id, version: record.version });
      if (factory.document?.id === record.id) { factory.document = null; factory.dirty = false; $("documentTitle").value = ""; $("documentTitle").disabled = true; $("outputContent").hidden = true; $("outputEmpty").hidden = false; ["saveDocument", "copyMarkdown", "downloadMarkdown", "downloadImage", "downloadPdf"].forEach((id) => { $(id).disabled = true; }); storeDraft(); }
      await refresh(); notice("题解已删除。");
    })); actions.append(open, remove); row.append(info, actions); $("historyList").append(row);
  });
}
function setJob(job) {
  factory.job = job; $("jobBanner").hidden = false; $("jobBanner").classList.toggle("running", job.status === "running");
  const running = job.status === "running"; $("generateBtn").disabled = running || !factory.data.configured; $("extractSkill").disabled = running || !factory.data.configured;
  $("jobMessage").textContent = running ? (job.kind === "extract" ? "正在从素材提炼 Skill，可以刷新页面后继续查看。" : "题解正在加工中，完成后会自动存入历史题解。") : job.status === "failed" ? job.error : job.kind === "extract" ? "Skill 已提炼完成。" : "题解已加工完成，已加入历史记录。";
  $("viewJobResult").hidden = job.status !== "succeeded";
  if (running) { clearTimeout(factory.poll); factory.poll = setTimeout(pollJob, 3000); }
}
async function pollJob() {
  try {
    const job = await api(`/api/factory/job?id=${factory.job.id}`); setJob(job);
    if (job.status !== "running") {
      await refresh();
      if (job.status === "succeeded") {
        if (job.kind === "extract" && !factory.profileDirty) { const profile = factory.data.profiles.find((item) => item.id === job.profile_id); if (profile && (!factory.profile || factory.profile.id === profile.id)) loadProfile(profile); }
        if (job.kind === "generate" && !factory.dirty) await openDocument(job.document_id, false);
      }
    }
  } catch (error) { notice(`暂时无法读取任务：${error.message}，稍后自动重试。`, true); factory.poll = setTimeout(pollJob, 8000); }
}
async function addImages(files) {
  for (const file of files) {
    if (factory.images.length >= 4) throw new Error("最多添加 4 张图片，请先移除部分图片。");
    if (!["image/png", "image/jpeg", "image/webp"].includes(file.type)) throw new Error("请选择 PNG、JPEG 或 WebP 图片。");
    if (file.size > 20 * 1024 * 1024) throw new Error("原始图片不能超过 20 MB。");
    const bitmap = await createImageBitmap(file); const scale = Math.min(1, 2200 / Math.max(bitmap.width, bitmap.height));
    const canvas = document.createElement("canvas"); canvas.width = Math.max(1, Math.round(bitmap.width * scale)); canvas.height = Math.max(1, Math.round(bitmap.height * scale));
    const context = canvas.getContext("2d"); context.fillStyle = "#ffffff"; context.fillRect(0, 0, canvas.width, canvas.height); context.drawImage(bitmap, 0, 0, canvas.width, canvas.height); bitmap.close();
    let value = canvas.toDataURL("image/jpeg", .88); if (value.length > 2000000) value = canvas.toDataURL("image/jpeg", .65);
    if (value.length > 2000000) throw new Error("图片内容过大，请拆分截图。");
    factory.images.push(value); renderImages();
  }
  $("imageFiles").value = "";
}
function renderImages() {
  $("imageList").replaceChildren(); factory.images.forEach((url, index) => { const card = document.createElement("div"); card.className = "factory-image"; const image = document.createElement("img"); image.src = url; image.alt = `题面图片 ${index + 1}`; const remove = document.createElement("button"); remove.type = "button"; remove.textContent = "×"; remove.setAttribute("aria-label", `移除图片 ${index + 1}`); remove.addEventListener("click", () => { factory.images.splice(index, 1); renderImages(); }); card.append(image, remove); $("imageList").append(card); });
}
async function exportDocument(format) {
  if (factory.exporting) return; factory.exporting = true;
  ["downloadImage", "downloadPdf"].forEach((id) => { $(id).disabled = true; }); notice("正在排版并导出…");
  try { const blob = await api("/api/factory/export", { format, markdown: $("markdownSource").value, title: $("documentTitle").value }, true); download(blob, filename(format)); notice("文件已生成。"); }
  finally { factory.exporting = false; ["downloadImage", "downloadPdf"].forEach((id) => { $(id).disabled = false; }); }
}
document.addEventListener("DOMContentLoaded", guarded(async () => {
  document.querySelectorAll("[data-tab]").forEach((button) => button.addEventListener("click", () => tab(button.dataset.tab)));
  document.querySelectorAll("[data-view]").forEach((button) => { if (button.tagName !== "BUTTON") return; button.addEventListener("click", () => { $("outputContent").dataset.view = button.dataset.view; document.querySelectorAll("button[data-view]").forEach((other) => { const selected = other === button; other.classList.toggle("selected", selected); other.setAttribute("aria-pressed", String(selected)); }); }); });
  $("historySearch").addEventListener("input", renderHistory);
  inputs.forEach((id) => $(id).addEventListener("input", storeDraft));
  ["documentTitle", "markdownSource"].forEach((id) => $(id).addEventListener("input", () => { factory.dirty = true; $("saveStatus").textContent = "有未保存的修改"; $("wordCount").textContent = `${$("markdownSource").value.length.toLocaleString()} 字符`; storeDraft(); clearTimeout(previewTimer); previewTimer = setTimeout(guarded(preview), 400); }));
  $("saveDocument").addEventListener("click", guarded(saveDocument));
  $("downloadMarkdown").addEventListener("click", () => download(new Blob([$("markdownSource").value], { type: "text/markdown;charset=utf-8" }), filename("md")));
  $("downloadImage").addEventListener("click", guarded(() => exportDocument("png"))); $("downloadPdf").addEventListener("click", guarded(() => exportDocument("pdf")));
  $("copyMarkdown").addEventListener("click", guarded(async () => { await navigator.clipboard.writeText($("markdownSource").value); notice("Markdown 已复制。"); }));
  $("generateForm").addEventListener("submit", guarded(async (event) => { event.preventDefault(); if (factory.job?.status === "running") return; if (factory.dirty) await saveDocument(); $("generateBtn").disabled = true; try { const job = await api("/api/factory/generate", { title: $("problemTitle").value, statement: $("statement").value, reference: $("reference").value, requirements: $("requirements").value, skill: activeSkill(), images: factory.images }); setJob(job); storeDraft(); } finally { $("generateBtn").disabled = factory.job?.status === "running"; } }));
  $("newProfile").addEventListener("click", () => { if (!factory.profileDirty || confirm("放弃当前风格未保存的修改，并新建风格吗？")) loadProfile(); });
  $("profileForm").addEventListener("input", () => { factory.profileDirty = true; $("profileStatus").textContent = "有未保存的修改"; });
  $("profileForm").addEventListener("submit", guarded(async (event) => { event.preventDefault(); await saveProfile(); notice("风格已保存。"); }));
  $("extractSkill").addEventListener("click", guarded(async () => { const profile = await saveProfile(); const job = await api("/api/factory/extract", { id: profile.id, version: profile.version }); setJob(job); }));
  $("useProfile").addEventListener("click", guarded(async () => { const profile = await saveProfile(); if (!profile.skill.trim()) throw new Error("请先提炼或填写 Skill。"); $("skillSelect").value = String(profile.id); storeDraft(); tab("workbench"); notice(`已选择「${profile.name}」。`); }));
  $("deleteProfile").addEventListener("click", guarded(async () => { if (!factory.profile || !confirm("删除这个风格及其素材吗？历史题解会保留。")) return; await api("/api/factory/delete-profile", { id: factory.profile.id, version: factory.profile.version }); await refresh(); loadProfile(); storeDraft(); notice("风格已删除。"); }));
  [["editorialFiles", "editorialSamples"], ["codeFiles", "codeSamples"]].forEach(([input, target]) => $(input).addEventListener("change", guarded(async () => { let combined = $(target).value; for (const file of $(input).files) { if (file.size > 240000) throw new Error("单个素材文件不能超过 240 KB。"); combined += `\n\n--- ${file.name} ---\n${await file.text()}`; } if (combined.length > 60000) throw new Error("素材合计不能超过 60000 字符。"); $(target).value = combined; factory.profileDirty = true; $("profileStatus").textContent = "有未保存的修改"; $(input).value = ""; })));
  $("imageFiles").addEventListener("change", guarded(() => addImages([...$("imageFiles").files])));
  $("imageDrop").addEventListener("keydown", (event) => { if (event.key === "Enter" || event.key === " ") { event.preventDefault(); $("imageFiles").click(); } });
  $("imageDrop").addEventListener("dragover", (event) => { event.preventDefault(); $("imageDrop").classList.add("dragging"); }); $("imageDrop").addEventListener("dragleave", () => $("imageDrop").classList.remove("dragging"));
  $("imageDrop").addEventListener("drop", guarded(async (event) => { event.preventDefault(); $("imageDrop").classList.remove("dragging"); await addImages([...event.dataTransfer.files]); }));
  $("statement").addEventListener("paste", guarded(async (event) => { const images = [...event.clipboardData.items].filter((item) => item.type.startsWith("image/")).map((item) => item.getAsFile()).filter(Boolean); if (images.length) { event.preventDefault(); await addImages(images); } }));
  $("viewJobResult").addEventListener("click", guarded(async () => { if (factory.job.kind === "generate") await openDocument(factory.job.document_id); else { const profile = factory.data.profiles.find((item) => item.id === factory.job.profile_id); if (factory.profileDirty && !confirm("当前风格有未保存的修改，放弃后查看生成结果吗？")) return; loadProfile(profile); if (!profile || profile.skill !== factory.job.result) { $("skillText").value = factory.job.result; factory.profileDirty = true; $("profileStatus").textContent = "生成结果待保存"; } tab("skills"); } }));
  window.addEventListener("beforeunload", (event) => { if (factory.profileDirty) { event.preventDefault(); event.returnValue = ""; } });
  try { const auth = await api("/api/state"); factory.csrf = auth.csrfToken; factory.user = auth.user; }
  catch (error) { $("loginRequired").hidden = false; return; }
  $("userName").textContent = factory.user.displayName; await refresh(); restoreDraft(); $("factoryApp").hidden = false;
  $("generateBtn").disabled = $("extractSkill").disabled = !factory.data.configured;
  if (!factory.data.configured) notice("加工厂模型尚未配置，请联系站点维护者。", true);
  const running = factory.data.jobs.find((job) => job.status === "running"); if (running) setJob(running); else if (factory.data.jobs[0]) setJob(factory.data.jobs[0]);
}));
