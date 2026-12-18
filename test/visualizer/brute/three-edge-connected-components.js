module.exports = function (input) {
  const { n, edges } = input;
  const m = edges.length;
  const same = Array.from({ length: n }, () => Array(n).fill(true));

  const applySubset = (skipIndices) => {
    const skip = new Array(m).fill(false);
    for (const idx of skipIndices) skip[idx] = true;

    const parent = new Array(n);
    for (let i = 0; i < n; ++i) parent[i] = i;
    const find = (x) => (parent[x] === x ? x : (parent[x] = find(parent[x])));
    const union = (a, b) => {
      a = find(a);
      b = find(b);
      if (a !== b) parent[a] = b;
    };

    for (let ei = 0; ei < m; ++ei) {
      if (!skip[ei]) {
        const { u, v } = edges[ei];
        union(u, v);
      }
    }

    const comp = new Array(n);
    for (let i = 0; i < n; ++i) comp[i] = find(i);

    for (let u = 0; u < n; ++u) {
      for (let v = u + 1; v < n; ++v) {
        if (comp[u] !== comp[v]) {
          same[u][v] = same[v][u] = false;
        }
      }
    }
  };

  // subsets of size 0, 1, 2
  applySubset([]); // empty set
  for (let i = 0; i < m; ++i) {
    applySubset([i]);
  }
  for (let i = 0; i < m; ++i) {
    for (let j = i + 1; j < m; ++j) {
      applySubset([i, j]);
    }
  }

  const result = new Array(n);
  for (let v = 0; v < n; ++v) {
    let minU = v;
    for (let u = 0; u < n; ++u) {
      if (same[u][v] && u < minU) {
        minU = u;
      }
    }
    result[v] = minU;
  }
  return result;
};
