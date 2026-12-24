"use strict";
document.addEventListener("DOMContentLoaded", () => {
  const $ = (id) => document.getElementById(id), core = window.ClassicsCore;
  const localOnly = document.body.dataset.progressMode === "local";
  const guestKey = document.body.dataset.storageKey || "cf-classics-guest-v1";
  const catalogURL = document.body.dataset.catalogUrl || "/classics-data.json";
  const icebergURL = document.body.dataset.icebergUrl || "/iceberg";
  let expandedModules = new Set();
  let catalog, nodes, progress = {}, selected = "discount", view = "tree", authenticated = false, csrf = "", editable = false, busy = false;
  const esc = (value) => String(value).replace(/[&<>"']/g, (char) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[char]));
  const filters = () => ({ query: $("search").value, category: $("category").value, filter: $("filter").value });
  const statusLabel = (node) => ({ new: "未开始", learning: "练习中", mastered: "已掌握" }[core.status(node, progress)]);
  const categoryName = (id) => catalog.categories.find((category) => category.id === id).name;
  function notice(message, error = false) { $("notice").textContent = message; $("notice").classList.toggle("error", error); }
  function writeURL() {
    const params = new URLSearchParams(); params.set("node", selected);
    if (view !== "tree") params.set("view", view);
    params.set("modules", [...expandedModules].join(","));
    if ($("search").value.trim()) params.set("q", $("search").value.trim());
    if ($("category").value !== "all") params.set("category", $("category").value);
    if ($("filter").value !== "all") params.set("filter", $("filter").value);
    history.replaceState(null, "", `${location.pathname}?${params}`);
  }
  function selectNode(id, scroll = false) {
    if (!nodes.has(id)) return;
    selected = id; render(); writeURL();
    if (scroll) $("detail").scrollIntoView({ block: "start" });
  }
  function renderTree(id) {
    const node = nodes.get(id), state = core.status(node, progress);
    return `<li><button type="button" class="tree-node ${!node.prerequisites.length ? "leaf" : ""} ${state}" data-node="${esc(id)}"><span>${esc(node.title)}</span><small>${!node.prerequisites.length ? "叶子 · " : ""}${esc(statusLabel(node))}</small></button>${node.prerequisites.length ? `<ul>${node.prerequisites.map(renderTree).join("")}</ul>` : ""}</li>`;
  }
  function renderModules() {
    const scroll = new Map([...document.querySelectorAll(".module-canvas")].map((element) => [element.dataset.moduleCanvas, element.scrollLeft]));
    $("moduleButtons").innerHTML = catalog.categories.map((category) => {
      const owned = catalog.nodes.filter((node) => node.category === category.id);
      const count = owned.filter((node) => core.status(node, progress) === "mastered").length;
      return `<button type="button" class="module-button" data-module="${esc(category.id)}" aria-expanded="${expandedModules.has(category.id)}" aria-controls="map-${esc(category.id)}"><span>${esc(category.name)}</span><small>${count} / ${owned.length} 已掌握</small><b aria-hidden="true">${expandedModules.has(category.id) ? "−" : "+"}</b></button>`;
    }).join("");
    const selectedPath = new Set(core.path(selected, nodes, {}).map((node) => node.id));
    $("moduleMaps").innerHTML = catalog.categories.map((category) => {
      if (!expandedModules.has(category.id)) return `<section id="map-${esc(category.id)}" hidden></section>`;
      const graph = core.moduleGraph(category.id, catalog), byId = new Map(graph.nodes.map((node) => [node.id, node]));
      const marker = `arrow-${category.id}`;
      const edges = graph.edges.map((edge) => {
        const from = byId.get(edge.from), to = byId.get(edge.to), x = from.x + 202, y = from.y + 30, endY = to.y + 30;
        return `<path class="graph-edge ${selectedPath.has(edge.from) && selectedPath.has(edge.to) ? "on-path" : ""}" d="M ${x} ${y} C ${x + 18} ${y}, ${to.x - 18} ${endY}, ${to.x - 5} ${endY}" marker-end="url(#${marker})"><title>${esc(from.title)} → ${esc(to.title)}</title></path>`;
      }).join("");
      const labels = Array.from({ length: graph.columns }, (_, index) => `<text class="graph-level" x="${24 + index * 238}" y="32">L${index} · ${index ? "进阶组合" : "叶子基础"}</text>`).join("");
      const boxes = graph.nodes.map((node) => {
        const chars = Array.from(node.title), lines = chars.length > 14 ? [chars.slice(0, 13).join(""), chars.slice(13).join("")] : [node.title];
        const state = core.status(node, progress);
        const caption = node.external ? `↗ ${categoryName(node.category)}` : state !== "new" ? statusLabel(node) : node.prerequisites.length ? `${node.prerequisites.length} 项先修` : "叶子 · 可直接刷";
        return `<g class="graph-node ${node.external ? "external" : ""} ${!node.prerequisites.length ? "leaf" : ""} ${state} ${node.id === selected ? "selected" : ""}" data-node="${esc(node.id)}" transform="translate(${node.x},${node.y})" role="button" tabindex="0" aria-label="${esc(node.title)}，${esc(caption)}"><title>${esc(node.title)} · ${esc(categoryName(node.category))} · ${esc(statusLabel(node))}</title><rect width="202" height="64" rx="5"/><text class="graph-node-title" x="13" y="${lines.length === 1 ? 25 : 20}">${lines.map((line, index) => `<tspan x="13" dy="${index ? 16 : 0}">${esc(line)}</tspan>`).join("")}</text><text class="graph-node-caption" x="13" y="${lines.length === 1 ? 47 : 54}">${esc(caption)}</text>${state === "mastered" ? '<text class="graph-check" x="183" y="19">✓</text>' : ""}</g>`;
      }).join("");
      return `<section id="map-${esc(category.id)}" class="module-map" aria-label="${esc(category.name)}层级图"><div class="module-map-heading"><h3>${esc(category.name)} <span>${graph.nodes.filter((node) => !node.external).length} 个模型 · ${graph.columns} 层</span></h3><button class="quiet" type="button" data-module="${esc(category.id)}" aria-label="收起${esc(category.name)}">收起 −</button></div><div class="module-canvas" data-module-canvas="${esc(category.id)}" tabindex="0" aria-label="可横向滚动的${esc(category.name)}关系图"><svg xmlns="http://www.w3.org/2000/svg" width="${graph.width}" height="${graph.height}" viewBox="0 0 ${graph.width} ${graph.height}" role="group" aria-label="${esc(category.name)}的先修层级"><defs><marker id="${marker}" markerWidth="7" markerHeight="7" refX="6" refY="3.5" orient="auto"><path d="M0 0 L7 3.5 L0 7 Z"/></marker></defs>${labels}${edges}${boxes}</svg></div></section>`;
    }).join("");
    document.querySelectorAll(".module-canvas").forEach((element) => { element.scrollLeft = scroll.get(element.dataset.moduleCanvas) || 0; });
    $("modulesCollapsed").hidden = expandedModules.size > 0;
  }
  function toggleModule(id) {
    if (!catalog || !catalog.categories.some((category) => category.id === id)) return;
    if (expandedModules.has(id)) expandedModules.delete(id); else expandedModules.add(id);
    renderModules(); writeURL();
    document.querySelector(`#moduleButtons [data-module="${id}"]`).focus({ preventScroll: true });
  }
  function renderDetail() {
    const node = nodes.get(selected), mastered = core.status(node, progress) === "mastered";
    const missing = node.prerequisites.filter((id) => progress[`node:${id}`] !== "mastered");
    const plan = core.path(selected, nodes, progress);
    const open = new Set([...$("detail").querySelectorAll("details[open]")].map((element) => element.id));
    const same = $("detail").dataset.currentNode === selected;
    const disclosure = (id, title, body) => `<details id="${id}" class="learning-details"${same && open.has(id) ? " open" : ""}><summary>${title}</summary>${body}</details>`;
    $("detail").dataset.currentNode = selected;
    $("detail").innerHTML = `<div class="detail-kicker"><span>${esc(categoryName(node.category))} / ${String(catalog.nodes.indexOf(node) + 1).padStart(2, "0")}</span><a href="${esc(location.pathname)}?node=${encodeURIComponent(node.id)}">模型链接 ↗</a></div><h2 class="detail-title">${esc(node.title)}</h2><p class="detail-summary">${esc(node.summary)}</p><div class="detail-status"><span class="classic-badge ${core.ready(node, progress) ? "ready" : ""}">${!node.prerequisites.length ? "叶子节点 · 可直接开刷" : missing.length ? `建议先补 ${missing.length} 项先修` : "先修已掌握 · 可以开刷"}</span><span class="classic-badge">${esc(statusLabel(node))}</span><span class="classic-badge">${node.problems.length} 道代表题</span></div><div class="detail-actions"><button type="button" id="markLearning" class="quiet" ${!editable || busy ? "disabled" : ""}>${core.status(node, progress) === "learning" ? "取消练习中" : "标记练习中"}</button><button type="button" id="markMastered" class="${mastered ? "quiet" : "primary"}" ${!editable || busy ? "disabled" : ""}>${mastered ? "撤销掌握" : "我已掌握这个模型 ✓"}</button></div><section class="tree-section" ${view === "list" ? "hidden" : ""}><h3>先修树</h3><p class="tree-description">上方是当前目标，下方是建议先修。先从最末端叶子刷起，再向上回到目标；同一模型可能出现在多个分支中，进度共用。</p><ul class="prereq-tree" aria-label="${esc(node.title)}的先修树">${renderTree(node.id)}</ul><div class="path-plan"><strong>${plan.length ? "建议补齐顺序" : "这条路线已全部掌握 ✓"}</strong>${plan.length ? `<ol>${plan.map((item) => `<li><button type="button" class="inline-node" data-node="${esc(item.id)}">${esc(item.title)}</button>${!item.prerequisites.length ? " · 叶子" : ""}</li>`).join("")}</ol>` : ""}</div></section><section><h3>先刷一道原型</h3>${node.problems.map((problem) => `<div class="problem-card"><div><small>${esc(problem.role)} · CSES ${esc(problem.id.slice(5))}</small><a href="${esc(problem.url)}" target="_blank" rel="noopener noreferrer">${esc(problem.title)} ↗</a></div><label class="problem-check"><input type="checkbox" data-problem="${esc(problem.id)}" ${progress[`problem:${problem.id}`] === "done" ? "checked" : ""} ${!editable || busy ? "disabled" : ""}>手动完成</label></div>`).join("")}<p class="manual-note">在 CSES 原平台阅读题面、提交代码。完成题目后手动勾选；是否掌握模型由你另行判断。</p></section>${disclosure("recognition", "什么时候会用到？", `<p>${esc(node.recognition)}</p>`)}${node.hints.map((hint, index) => disclosure(`hint-${index}`, `提示 ${index + 1} · ${index ? "关键转移与复杂度" : "先想一个观察"}`, `<p>${esc(hint)}</p>`)).join("")}${disclosure("pitfall", "易错点与掌握自测", `<p class="pitfall">${esc(node.pitfall)}</p><p><strong>试着不看资料回答：</strong>${esc(node.mastery)}</p>`)}<div class="detail-reading"><a href="${esc(node.reading.url)}" target="_blank" rel="noopener noreferrer">${esc(node.reading.title)} ↗</a><a href="${esc(icebergURL)}?topic=${encodeURIComponent(node.topicId)}">在算法冰山中查看 ↗</a></div>`;
    $("markLearning").addEventListener("click", () => save(`node:${node.id}`, core.status(node, progress) === "learning" ? "new" : "learning"));
    $("markMastered").addEventListener("click", () => save(`node:${node.id}`, mastered ? "new" : "mastered"));
  }
  function render() {
    if (!catalog) return;
    const mastered = catalog.nodes.filter((node) => core.status(node, progress) === "mastered");
    const ready = catalog.nodes.filter((node) => core.status(node, progress) !== "mastered" && core.ready(node, progress));
    $("modelCount").textContent = catalog.nodes.length;
    $("problemCount").textContent = new Set(catalog.nodes.flatMap((node) => node.problems.map((problem) => problem.id))).size;
    $("masteredCount").textContent = mastered.length; $("readyCount").textContent = ready.length;
    const recommendations = [...ready].sort((a, b) => Number(core.status(b, progress) === "learning") - Number(core.status(a, progress) === "learning") || a.depth - b.depth).slice(0, 3);
    $("recommendations").innerHTML = recommendations.length ? recommendations.map((node, index) => `<button type="button" class="next-card" data-node="${esc(node.id)}"><small>NEXT / 0${index + 1}</small><strong>${esc(node.title)}</strong><p>${esc(node.summary)}</p><span class="next-foot"><span>${!node.prerequisites.length ? "叶子节点" : "先修已掌握"} · ${esc(categoryName(node.category))}</span><span>去练习 ↗</span></span></button>`).join("") : '<p class="classic-empty">本目录已全部掌握。可以回看自测，或撤销掌握后重新练习。</p>';
    const visible = catalog.nodes.filter((node) => core.matches(node, catalog, progress, filters()));
    $("resultCount").textContent = `${visible.length} / ${catalog.nodes.length} 个模型 · 虚线节点为叶子 · 实心绿点为已掌握`;
    $("empty").hidden = visible.length > 0;
    $("catalog").innerHTML = catalog.categories.map((category) => {
      const items = visible.filter((node) => node.category === category.id).sort((a, b) => a.depth - b.depth);
      return items.length ? `<section class="catalog-group"><h3>${esc(category.name)}<span>${items.length}</span></h3>${items.map((node) => `<button type="button" class="catalog-item ${core.status(node, progress)}" data-node="${esc(node.id)}" aria-current="${selected === node.id}"><span class="status-dot" aria-hidden="true"></span><span class="catalog-name">${esc(node.title)}</span><small>${core.status(node, progress) !== "new" ? statusLabel(node) : !node.prerequisites.length ? "叶子" : core.ready(node, progress) ? "可刷" : `${node.prerequisites.length} 先修`}</small></button>`).join("")}</section>` : "";
    }).join("");
    document.querySelectorAll("[data-view]").forEach((button) => button.setAttribute("aria-pressed", String(button.dataset.view === view)));
    renderModules(); renderDetail();
  }
  async function save(key, value) {
    if (!editable || busy) return;
    busy = true; render();
    try {
      if (authenticated) {
        const response = await fetch("/api/classics/progress", { method: "POST", headers: { "Content-Type": "application/json", "X-CSRF-Token": csrf }, body: JSON.stringify({ key, value }) });
        const result = await response.json();
        if (!response.ok) throw new Error(result.message || "保存失败，请重试。");
        progress = core.cleanProgress(catalog, result.progress);
      } else {
        const next = { ...progress }; if (value === "new") delete next[key]; else next[key] = value;
        localStorage.setItem(guestKey, JSON.stringify(next)); progress = next;
      }
      notice(authenticated ? "进度已保存到账号。" : "进度已保存在当前浏览器。");
    } catch (error) { notice(error.message || "无法保存进度，请检查浏览器存储权限后重试。", true); }
    finally { busy = false; render(); }
  }
  function readURL() {
    const params = new URLSearchParams(location.search);
    selected = nodes.has(params.get("node")) ? params.get("node") : "discount";
    view = params.get("view") === "list" ? "list" : "tree";
    expandedModules = params.has("modules") ? new Set((params.get("modules") || "").split(",").filter((id) => catalog.categories.some((category) => category.id === id))) : new Set([nodes.get(selected).category]);
    $("search").value = (params.get("q") || "").slice(0, 120);
    $("category").value = catalog.categories.some((category) => category.id === params.get("category")) ? params.get("category") : "all";
    $("filter").value = ["leaf", "ready", "learning", "unfinished", "mastered"].includes(params.get("filter")) ? params.get("filter") : "all";
  }
  async function load() {
    $("loadError").hidden = true; $("startLeaf").disabled = true;
    const progressRequest = localOnly ? Promise.resolve({ data: { guest: true } }) : fetch("/api/classics/progress").then(async (response) => {
      if (response.status === 401) return { guest: true };
      if (!response.ok) throw new Error("进度暂时无法读取，刷新后再记录。");
      return response.json();
    }).then((data) => ({ data }), (error) => ({ error }));
    try {
      const response = await fetch(catalogURL); if (!response.ok) throw new Error("目录加载失败");
      catalog = await response.json(); nodes = core.validate(catalog);
      $("category").replaceChildren(new Option("全部领域", "all"), ...catalog.categories.map((category) => new Option(category.name, category.id)));
      const result = await progressRequest;
      editable = !result.error; authenticated = Boolean(result.data && !result.data.guest);
      $("loginLink").hidden = localOnly || authenticated || Boolean(result.error);
      if (result.error) { progress = {}; $("accountState").textContent = "进度读取失败 · 暂时只读"; notice(result.error.message, true); }
      else if (authenticated) { csrf = result.data.csrfToken; progress = core.cleanProgress(catalog, result.data.progress); $("accountState").textContent = "账号进度 · 登录后跨设备同步"; }
      else {
        try { progress = core.cleanProgress(catalog, JSON.parse(localStorage.getItem(guestKey) || "{}")); }
        catch (_) { progress = {}; }
        $("accountState").textContent = localOnly ? "进度仅存当前浏览器；与知识点题单的勾选分别记录。" : "访客进度仅存此浏览器；登录后使用独立账号记录。";
      }
      readURL(); $("classicLayout").hidden = false; $("startLeaf").disabled = false; $("expandModules").disabled = false; $("collapseModules").disabled = false; render();
    } catch (_) { $("loadError").hidden = false; $("classicLayout").hidden = true; $("resultCount").textContent = "目录加载失败，请重试。"; $("accountState").textContent = "等待目录加载"; }
  }
  $("filters").addEventListener("submit", (event) => event.preventDefault());
  ["search", "category", "filter"].forEach((id) => $(id).addEventListener(id === "search" ? "input" : "change", () => { render(); writeURL(); }));
  document.addEventListener("click", (event) => {
    const node = event.target.closest("[data-node]"); if (node) selectNode(node.dataset.node, !node.classList.contains("tree-node") && !node.classList.contains("inline-node"));
    const module = event.target.closest("[data-module]"); if (module) toggleModule(module.dataset.module);
    const toggle = event.target.closest("[data-view]"); if (toggle) { view = toggle.dataset.view; render(); writeURL(); }
  });
  document.addEventListener("keydown", (event) => {
    const node = event.target.closest(".graph-node[data-node]");
    if (node && (event.key === "Enter" || event.key === " ")) { event.preventDefault(); selectNode(node.dataset.node, true); }
  });
  $("expandModules").addEventListener("click", () => { expandedModules = new Set(catalog.categories.map((category) => category.id)); renderModules(); writeURL(); });
  $("collapseModules").addEventListener("click", () => { expandedModules.clear(); renderModules(); writeURL(); });
  document.addEventListener("change", (event) => {
    const input = event.target.closest("input[data-problem]");
    if (input) save(`problem:${input.dataset.problem}`, input.checked ? "done" : "new");
  });
  function clearFilters() { $("search").value = ""; $("category").value = "all"; $("filter").value = "all"; render(); writeURL(); }
  $("clearFilters").addEventListener("click", clearFilters);
  $("startLeaf").addEventListener("click", () => {
    $("search").value = ""; $("category").value = "all"; $("filter").value = "leaf";
    const leaf = catalog.nodes.find((node) => !node.prerequisites.length && core.status(node, progress) !== "mastered") || catalog.nodes.find((node) => !node.prerequisites.length);
    selectNode(leaf.id); $("explorer").scrollIntoView({ block: "start" });
  });
  $("retryLoad").addEventListener("click", load);
  window.addEventListener("popstate", () => { if (catalog) { readURL(); render(); } });
  window.addEventListener("storage", (event) => { if (event.key === guestKey && !authenticated && editable && catalog) { try { progress = core.cleanProgress(catalog, JSON.parse(event.newValue || "{}")); render(); } catch (_) { /* Ignore malformed storage from another tab. */ } } });
  load();
});
