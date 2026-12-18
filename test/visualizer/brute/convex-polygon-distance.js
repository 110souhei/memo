module.exports = (input, result) => {
  const { p, q } = input;
  const cross = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);

  const onSegment = (a, b, c) => {
    if (Math.min(a[0], b[0]) <= c[0] && c[0] <= Math.max(a[0], b[0]) &&
        Math.min(a[1], b[1]) <= c[1] && c[1] <= Math.max(a[1], b[1])) return true;
    return false;
  };

  const segIntersect = (p1, p2, q1, q2) => {
    const o1 = cross(p1, p2, q1);
    const o2 = cross(p1, p2, q2);
    const o3 = cross(q1, q2, p1);
    const o4 = cross(q1, q2, p2);

    if (o1 === 0 && onSegment(p1, p2, q1)) return true;
    if (o2 === 0 && onSegment(p1, p2, q2)) return true;
    if (o3 === 0 && onSegment(q1, q2, p1)) return true;
    if (o4 === 0 && onSegment(q1, q2, p2)) return true;

    if ((o1 > 0 && o2 < 0 || o1 < 0 && o2 > 0) &&
        (o3 > 0 && o4 < 0 || o3 < 0 && o4 > 0)) return true;
    return false;
  };

  const pointInPolygon = (pt, poly) => {
    let cnt = 0;
    const n = poly.length;
    for (let i = 0; i < n; i++) {
      const a = poly[i];
      const b = poly[(i + 1) % n];
      if (((a[1] <= pt[1] && pt[1] < b[1]) || (b[1] <= pt[1] && pt[1] < a[1]))) {
        const xCross = a[0] + (pt[1] - a[1]) * (b[0] - a[0]) / (b[1] - a[1]);
        if (xCross > pt[0]) cnt++;
      }
    }
    return cnt % 2 === 1;
  };

  const distPointSegment = (p, a, b) => {
    const vx = b[0] - a[0], vy = b[1] - a[1];
    const wx = p[0] - a[0], wy = p[1] - a[1];
    const c1 = vx * wx + vy * wy;
    const c2 = vx * vx + vy * vy;
    let t = c1 / c2;
    if (t < 0) t = 0;
    else if (t > 1) t = 1;
    const projX = a[0] + t * vx;
    const projY = a[1] + t * vy;
    const dx = p[0] - projX, dy = p[1] - projY;
    return Math.hypot(dx, dy);
  };

  // Check edge intersections and containment
  let zero = false;
  const check = (polyA, polyB) => {
    const nA = polyA.length, nB = polyB.length;
    for (let i = 0; i < nA; i++) {
      const a1 = polyA[i];
      const a2 = polyA[(i + 1) % nA];
      for (let j = 0; j < nB; j++) {
        const b1 = polyB[j];
        const b2 = polyB[(j + 1) % nB];
        if (segIntersect(a1, a2, b1, b2)) { zero = true; return; }
      }
    }
    for (const pt of polyA) {
      if (pointInPolygon(pt, polyB)) { zero = true; return; }
    }
    for (const pt of polyB) {
      if (pointInPolygon(pt, polyA)) { zero = true; return; }
    }
  };
  check(p, q);
  if (zero) return 0;

  // Compute minimal distance
  let minDist = Infinity;
  const nP = p.length, nQ = q.length;
  for (const pt of p) {
    for (let i = 0; i < nQ; i++) {
      const a = q[i];
      const b = q[(i + 1) % nQ];
      minDist = Math.min(minDist, distPointSegment(pt, a, b));
    }
  }
  for (const pt of q) {
    for (let i = 0; i < nP; i++) {
      const a = p[i];
      const b = p[(i + 1) % nP];
      minDist = Math.min(minDist, distPointSegment(pt, a, b));
    }
  }

  if (result === undefined) return minDist;
  return Math.abs(result - minDist) <= 1e-6 ? result : minDist;
};
