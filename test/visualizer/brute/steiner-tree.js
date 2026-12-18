module.exports = input => {
  const { n, terminals, edges } = input;
  const K = terminals.length;
  if (K <= 1) return 0;
  const M = edges.length;
  let best = Infinity;
  const parent = new Array(n);

  const find = (x) => {
    while (parent[x] !== x) {
      parent[x] = parent[parent[x]];
      x = parent[x];
    }
    return x;
  };

  const union = (a, b) => {
    let pa = find(a);
    let pb = find(b);
    if (pa === pb) return;
    parent[pb] = pa;
  };

  const halfMask = 1 << M;
  for (let mask = 0; mask < halfMask; mask++) {
    // quick weight bound
    let weight = 0;
    const bits = [];
    for (let i = 0; i < M; i++) {
      if ((mask >> i) & 1) {
        const e = edges[i];
        weight += e.w;
        if (weight >= best) {
          break;
        }
        bits.push(e);
      }
    }
    if (weight >= best) continue;
    for (let i = 0; i < n; i++) parent[i] = i;
    for (const e of bits) union(e.u, e.v);
    const root = find(terminals[0]);
    let ok = true;
    for (let i = 1; i < K; i++) {
      if (find(terminals[i]) !== root) {
        ok = false;
        break;
      }
    }
    if (ok && weight < best) best = weight;
  }
  return best === Infinity ? -1 : best;
};
