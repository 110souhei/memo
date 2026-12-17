module.exports = input => {
  const { n, edges } = input;
  if (n === 0) return [];
  // Convert to 0‑based if necessary
  let maxv = -1;
  for (const e of edges) {
    if (e.u > maxv) maxv = e.u;
    if (e.v > maxv) maxv = e.v;
  }
  let edges0;
  if (maxv === n) {
    edges0 = edges.map(e => ({ u: e.u - 1, v: e.v - 1 }));
  } else {
    edges0 = edges;
  }

  // Build adjacency list for component detection
  const adj = Array.from({ length: n }, () => []);
  for (const e of edges0) {
    adj[e.u].push(e.v);
    adj[e.v].push(e.u);
  }

  // DSU on 2n nodes
  const parent = new Array(2 * n);
  for (let i = 0; i < 2 * n; i++) parent[i] = i;

  const find = x => {
    let root = x;
    while (parent[root] !== root) root = parent[root];
    while (parent[x] !== x) {
      const next = parent[x];
      parent[x] = root;
      x = next;
    }
    return root;
  };

  const union = (a, b) => {
    const ra = find(a);
    const rb = find(b);
    if (ra !== rb) parent[rb] = ra;
  };

  for (const e of edges0) {
    union(e.u, e.v + n);
    union(e.v, e.u + n);
  }

  // Check for contradictions
  for (let v = 0; v < n; v++) {
    if (find(v) === find(v + n)) return null;
  }

  // Determine colors
  const color = new Array(n).fill(0);
  const visited = new Array(n).fill(false);

  for (let i = 0; i < n; i++) {
    if (visited[i]) continue;
    const queue = [i];
    visited[i] = true;
    const comp = [];
    let head = 0;
    while (head < queue.length) {
      const v = queue[head++];
      comp.push(v);
      for (const nb of adj[v]) {
        if (!visited[nb]) {
          visited[nb] = true;
          queue.push(nb);
        }
      }
    }
    const s = Math.min(...comp);
    const rootS = find(s);
    for (const v of comp) {
      if (find(v) === rootS) color[v] = 0;
      else color[v] = 1;
    }
  }

  return color;
};
