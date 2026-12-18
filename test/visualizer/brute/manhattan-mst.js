module.exports = input => {
  const n = input.length;
  if (n === 0) return 0;
  const INF = Number.MAX_SAFE_INTEGER;
  const inMST = new Array(n).fill(false);
  const minDist = new Array(n).fill(INF);
  minDist[0] = 0;
  let totalWeight = 0;

  for (let i = 0; i < n; i++) {
    let next = -1;
    let best = INF;
    for (let j = 0; j < n; j++) {
      if (!inMST[j] && minDist[j] < best) {
        best = minDist[j];
        next = j;
      }
    }
    if (next === -1) break;
    inMST[next] = true;
    totalWeight += best;
    const [nx, ny] = input[next];
    for (let k = 0; k < n; k++) {
      if (!inMST[k]) {
        const [ux, uy] = input[k];
        const dist = Math.abs(nx - ux) + Math.abs(ny - uy);
        if (dist < minDist[k]) minDist[k] = dist;
      }
    }
  }
  return totalWeight;
};
