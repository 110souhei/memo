module.exports = input => {
  const n = input.n;
  const edges = input.edges || [];
  const m = edges.length;
  const adj = Array.from({ length: n }, () => []);

  for (let i = 0; i < m; i++) {
    const { u, v } = edges[i];
    adj[u].push({ to: v, id: i });
    adj[v].push({ to: u, id: i });
  }

  const countComponents = (skipVerts, skipEdges) => {
    const visited = new Array(n).fill(false);
    let comps = 0;

    for (let i = 0; i < n; i++) {
      if (skipVerts.has(i) || visited[i]) continue;
      comps++;
      const stack = [i];
      visited[i] = true;
      while (stack.length) {
        const v = stack.pop();
        for (const { to, id } of adj[v]) {
          if (skipVerts.has(to) || skipEdges.has(id) || visited[to]) continue;
          visited[to] = true;
          stack.push(to);
        }
      }
    }
    return comps;
  };

  const originalComps = countComponents(new Set(), new Set());

  const bridges = [];
  for (let i = 0; i < m; i++) {
    const comps = countComponents(new Set(), new Set([i]));
    if (comps > originalComps) bridges.push(i);
  }

  const articulation = [];
  for (let v = 0; v < n; v++) {
    const comps = countComponents(new Set([v]), new Set());
    if (comps > originalComps) articulation.push(v);
  }

  return { bridges, articulation };
};
