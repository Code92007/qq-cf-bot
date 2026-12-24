"use strict";
document.addEventListener("DOMContentLoaded", () => {
  const byId = (id) => document.getElementById(id);
  const regional = new URLSearchParams(location.search).get("view") === "regional";
  const widget = byId("regionalRankings");
  const columns = regional ? [["total", "综合 AC"], ["oral", "口胡 AC"], ["code", "代码 AC"], ["onsite", "现场通过"]] : [["total", "口胡 AC 总数"], ["single", "单题 / 专项"], ["contest", "套题 VP"], ["regional", "区域赛"], ["lists", "个人题单"]];
  let data;
  function row(values, header = false) { const tr = document.createElement("tr"); values.forEach((value) => { const td = document.createElement(header ? "th" : "td"); td.textContent = value; if (header) td.scope = "col"; tr.append(td); }); return tr; }
  function render() {
    if (!data || widget) return;
    const source = data[regional ? "regional" : "oral"];
    const query = byId("rankingSearch").value.trim().toLowerCase(); const key = byId("rankingSort").value;
    const rows = [...source].sort((a, b) => b[key] - a[key] || a.userId - b.userId);
    let last = null; let rank = 0;
    rows.forEach((item, index) => { if (last !== item[key]) { rank = index + 1; last = item[key]; } item.currentRank = rank; });
    const visible = rows.filter((item) => item.displayName.toLowerCase().includes(query));
    byId("rankingTable").tHead.replaceChildren(row(["排名", "用户", ...columns.map((item) => item[1])], true));
    byId("rankingTable").tBodies[0].replaceChildren(...visible.map((item) => row([item.currentRank, item.displayName, ...columns.map(([key]) => item[key].toLocaleString())])));
    byId("rankingStatus").textContent = `共 ${source.length} 位用户${query ? ` · 匹配 ${visible.length} 位` : ""} · 按题去重 · 最多延迟 30 秒`;
    byId("rankingFootnote").textContent = regional ? `统计区域赛墙收录的 ${data.regionalProblems} 题。综合 AC 为口胡、代码及现场通过的并集，与个人墙的综合视角一致；各列可以重叠。代码统计只使用平台 AC 证据。` : "总数按同一题去重，CF / Gym、洛谷及已映射区域赛镜像合并。各板块分别去重，因此相加可能大于总数。仅计入审核通过的口胡记录；手动完成、代码 AC 和加工厂生成均不计入。个人题单删除后，其对应练习记录也随之移除。";
  }
  async function load() {
    const status = widget ? byId("regionalRankingStatus") : byId("rankingStatus");
    try {
      const response = await fetch("/api/rankings"); if (!response.ok) throw new Error("统计暂时不可用，请稍后重试。"); data = await response.json();
      if (widget) {
        const table = byId("regionalRankingTable"); table.replaceChildren();
        const head = document.createElement("thead"); head.append(row(["排名", "用户", "综合 AC", "口胡", "代码", "现场"], true));
        const body = document.createElement("tbody"); data.regional.forEach((item) => body.append(row([item.rank, item.displayName, item.total, item.oral, item.code, item.onsite]))); table.append(head, body);
        status.textContent = `全站 ${data.regional.length} 位用户 · 综合为口胡、代码和现场通过的并集，按题去重 · 最多延迟 30 秒`;
      } else render();
    } catch (error) { status.textContent = error.message; }
  }
  if (widget) { widget.addEventListener("toggle", () => { if (widget.open) load(); }); return; }
  byId(regional ? "regionalRankingTab" : "oralRankingTab").setAttribute("aria-current", "page");
  byId("rankingTitle").textContent = regional ? "全站区域赛 AC" : "全站口胡 AC";
  byId("rankingHelp").textContent = regional ? "汇总每个人在区域赛墙上的完成题量，支持按口胡、代码和现场通过排序。" : "汇总单题、套题 VP、区域赛和个人题单中的口胡通过记录。重复练习同一题，总数只计一次。";
  columns.forEach(([value, label]) => byId("rankingSort").add(new Option(`按${label}排序`, value)));
  byId("rankingSearch").addEventListener("input", render); byId("rankingSort").addEventListener("change", render); byId("refreshRankings").addEventListener("click", load); load();
});
