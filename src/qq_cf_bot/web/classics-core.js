/* Shared pure model logic, also exercised by the Node regression suite. */
(function (root) {
  "use strict";
  const nodeKey = (id) => `node:${id}`;
  function status(node, progress) { return progress[nodeKey(node.id)] || "new"; }
  function ready(node, progress) { return node.prerequisites.every((id) => progress[nodeKey(id)] === "mastered"); }
  function validate(catalog) {
    const nodes = new Map(catalog.nodes.map((node) => [node.id, node]));
    if (nodes.size !== catalog.nodes.length) throw new Error("模型编号重复");
    const visited = new Set(), active = new Set();
    function walk(id) {
      if (!nodes.has(id)) throw new Error("先修模型不存在");
      if (active.has(id)) throw new Error("先修关系存在循环");
      if (visited.has(id)) return;
      active.add(id); nodes.get(id).prerequisites.forEach(walk); active.delete(id); visited.add(id);
    }
    nodes.forEach((node) => walk(node.id)); return nodes;
  }
  function cleanProgress(catalog, raw) {
    const result = {};
    if (!raw || typeof raw !== "object" || Array.isArray(raw)) return result;
    catalog.nodes.forEach((node) => {
      if (["learning", "mastered"].includes(raw[nodeKey(node.id)])) result[nodeKey(node.id)] = raw[nodeKey(node.id)];
      node.problems.forEach((problem) => { if (raw[`problem:${problem.id}`] === "done") result[`problem:${problem.id}`] = "done"; });
    }); return result;
  }
  function matches(node, catalog, progress, { query = "", category = "all", filter = "all" } = {}) {
    const text = [node.title, node.summary, node.recognition, node.id, ...node.problems.flatMap((p) => [p.id, p.title]), node.reading.title].join(" ").toLocaleLowerCase();
    const words = query.trim().toLocaleLowerCase().split(/\s+/).filter(Boolean);
    return (category === "all" || node.category === category) && words.every((word) => text.includes(word)) &&
      (filter === "all" || (filter === "leaf" && !node.prerequisites.length) ||
       (filter === "ready" && status(node, progress) !== "mastered" && ready(node, progress)) ||
       (filter === "mastered" && status(node, progress) === "mastered") ||
       (filter === "learning" && status(node, progress) === "learning") ||
       (filter === "unfinished" && status(node, progress) !== "mastered"));
  }
  function path(id, nodes, progress) {
    const result = [], seen = new Set();
    function visit(key) {
      if (seen.has(key)) return;
      seen.add(key); const node = nodes.get(key);
      if (!node) return;
      node.prerequisites.forEach(visit);
      if (status(node, progress) !== "mastered") result.push(node);
    }
    visit(id); return result;
  }
  function moduleGraph(category, catalog) {
    const byId = validate(catalog), needed = new Set();
    function include(id) {
      if (needed.has(id)) return;
      needed.add(id); byId.get(id).prerequisites.forEach(include);
    }
    catalog.nodes.filter((node) => node.category === category).forEach((node) => include(node.id));
    const levels = new Map();
    function level(id) {
      if (!levels.has(id)) levels.set(id, Math.max(0, ...byId.get(id).prerequisites.map((p) => level(p) + 1)));
      return levels.get(id);
    }
    const groups = [];
    catalog.nodes.filter((node) => needed.has(node.id)).forEach((node) => (groups[level(node.id)] ||= []).push(node));
    const rows = Math.max(1, ...groups.map((group) => group.length));
    const positions = new Map();
    groups.forEach((group, column) => group.forEach((node, row) => positions.set(node.id,
      { x: 24 + column * 238, y: 72 + (row + (rows - group.length) / 2) * 90 })));
    const graphNodes = catalog.nodes.filter((node) => needed.has(node.id)).map((node) => ({
      ...node, ...positions.get(node.id), external: node.category !== category, level: level(node.id)
    }));
    const edges = graphNodes.flatMap((node) => node.prerequisites.map((id) => ({ from: id, to: node.id })));
    return { nodes: graphNodes, edges, columns: groups.length, width: Math.max(286, groups.length * 238 + 16), height: rows * 90 + 95 };
  }
  const api = { status, ready, validate, cleanProgress, matches, path, moduleGraph };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.ClassicsCore = api;
})(typeof globalThis !== "undefined" ? globalThis : this);
