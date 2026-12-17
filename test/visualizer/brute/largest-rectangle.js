module.exports = input => {
  const h = input;
  const n = h.length;
  let best = 0;
  for (let l = 0; l < n; ++l) {
    let currentMin = Infinity;
    for (let r = l; r < n; ++r) {
      currentMin = Math.min(currentMin, h[r]);
      const area = (r - l + 1) * currentMin;
      if (area > best) best = area;
    }
  }
  return best;
};
