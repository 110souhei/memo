module.exports = input => {
  const { n, edges } = input;
  const incoming = Array.from({ length: n }, () => []);
  for (const e of edges) {
    if (e.v !== e.u) incoming[e.v].push(e);
  }
  for (let v = 1; v < n; v++) {
    if (incoming[v].length === 0) return -1;
  }
  const minW = Array(n).fill(0);
  for (let v = 1; v < n; v++) {
    let m = Infinity;
    for (const e of incoming[v]) if (e.w < m) m = e.w;
    minW[v] = m;
  }
  const remMin = Array(n + 1).fill(0);
  for (let i = n - 1; i >= 1; i--) remMin[i] = remMin[i + 1] + minW[i];

  let best = Infinity;
  const chosen = Array(n).fill(null);

  function backtrack(v, weight) {
    if (weight + remMin[v] >= best) return;
    if (v === n) {
      for (let s = 1; s < n; s++) {
        let cur = s;
        const seen = new Set();
        while (cur !== 0) {
          if (seen.has(cur)) return;
          seen.add(cur);
          cur = chosen[cur].u;
        }
      }
      if (weight < best) best = weight;
      return;
    }
    for (const e of incoming[v]) {
      chosen[v] = e;
      backtrack(v + 1, weight + e.w);
    }
  }

  backtrack(1, 0);
  return best === Infinity ? -1 : best;
};
