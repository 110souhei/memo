module.exports = input => {
  const n = input.length;
  const results = [];
  for (let len = 1; len <= n; len++) {
    const pts = [];
    for (let i = 0; i < len; i++) {
      const p = input[i];
      pts.push({ x: p[0], y: p[1], idx: i });
    }
    pts.sort((a, b) => {
      if (a.x !== b.x) return a.x - b.x;
      return a.y - b.y;
    });

    const cross = (o, a, b) => {
      return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
    };

    const lower = [];
    for (const pt of pts) {
      while (lower.length >= 2 && cross(lower[lower.length - 2], lower[lower.length - 1], pt) <= 0) {
        lower.pop();
      }
      lower.push(pt);
    }

    const upper = [];
    for (let i = pts.length - 1; i >= 0; i--) {
      const pt = pts[i];
      while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], pt) <= 0) {
        upper.pop();
      }
      upper.push(pt);
    }

    if (len === 1) { results.push([0]); continue; }
    lower.pop();
    upper.pop();
    const hull = lower.concat(upper);
    const indices = hull.map(p => p.idx).sort((a, b) => a - b);
    results.push(indices);
  }
  return results;
};
