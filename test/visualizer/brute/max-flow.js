module.exports = input => {
  const { n, edges } = input;
  let best = Infinity;
  const limit = 1 << n;
  for (let mask = 0; mask < limit; ++mask) {
    if (!(mask & 1)) continue; // source must be in S
    if (mask & (1 << (n - 1))) continue; // sink must not be in S
    let sum = 0;
    for (const { u, v, w } of edges) {
      if ((mask & (1 << u)) && !(mask & (1 << v))) sum += w;
    }
    if (sum < best) best = sum;
  }
  return best;
};
