module.exports = (input, result) => {
  const n = input.length;
  if (!Array.isArray(result)) return 'result is not an array';

  const points = input.map((p, i) => ({ x: p[0], y: p[1], i }));

  const used = new Set();
  const seen = new Set();
  let totalArea2 = 0;

  const cross = (a, b, c) => (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);

  // Validate triangles
  for (const tri of result) {
    if (!Array.isArray(tri) || tri.length !== 3)
      return 'triangle does not have 3 indices';
    const [ia, ib, ic] = tri;
    if (![ia, ib, ic].every(v => typeof v === 'number' && Number.isInteger(v)))
      return 'triangle indices are not integers';
    if (![ia, ib, ic].every(v => v >= 0 && v < n))
      return 'triangle index out of range';
    if (ia === ib || ib === ic || ia === ic)
      return 'triangle has repeated indices';

    used.add(ia);
    used.add(ib);
    used.add(ic);

    const A = points[ia];
    const B = points[ib];
    const C = points[ic];
    const area2 = Math.abs(cross(A, B, C));
    if (area2 === 0) return 'triangle has zero area';
    totalArea2 += area2;

    const key = [ia, ib, ic].sort((x, y) => x - y).join(',');
    if (seen.has(key)) return 'duplicate triangle';
    seen.add(key);
  }

  // Every point must be used
  for (let k = 0; k < n; ++k) {
    if (!used.has(k)) return 'point not in any triangle';
  }

  // In-circle test
  const incircleDeterminant = (ax, ay, bx, by, cx, cy, dx, dy) => {
    const axm = ax - dx, aym = ay - dy;
    const bxm = bx - dx, bym = by - dy;
    const cxm = cx - dx, cym = cy - dy;
    const a2 = axm * axm + aym * aym;
    const b2 = bxm * bxm + bym * bym;
    const c2 = cxm * cxm + cym * cym;
    return (
      axm * (bym * c2 - cym * b2) -
      aym * (bxm * c2 - cxm * b2) +
      a2 * (bxm * cym - bym * cxm)
    );
  };

  for (const tri of result) {
    const [ia, ib, ic] = tri;
    const A = points[ia];
    const B = points[ib];
    const C = points[ic];
    const orientation = cross(A, B, C);
    if (orientation === 0) continue; // already checked zero area

    for (let d = 0; d < n; ++d) {
      if (d === ia || d === ib || d === ic) continue;
      const D = points[d];
      const det = incircleDeterminant(A.x, A.y, B.x, B.y, C.x, C.y, D.x, D.y);
      if (orientation > 0 && det > 0)
        return `point ${d} inside circumcircle of triangle ${ia},${ib},${ic}`;
      if (orientation < 0 && det < 0)
        return `point ${d} inside circumcircle of triangle ${ia},${ib},${ic}`;
    }
  }

  // Convex hull area via monotone chain
  const sorted = [...points].sort((a, b) => a.x === b.x ? a.y - b.y : a.x - b.x);
  const crossFunc = (o, a, b) => (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
  const lower = [];
  for (const p of sorted) {
    while (lower.length >= 2 && crossFunc(lower[lower.length - 2], lower[lower.length - 1], p) <= 0)
      lower.pop();
    lower.push(p);
  }
  const upper = [];
  for (let i = sorted.length - 1; i >= 0; --i) {
    const p = sorted[i];
    while (upper.length >= 2 && crossFunc(upper[upper.length - 2], upper[upper.length - 1], p) <= 0)
      upper.pop();
    upper.push(p);
  }
  lower.pop();
  upper.pop();
  const hull = lower.concat(upper);

  let hullArea2 = 0;
  for (let i = 0; i < hull.length; ++i) {
    const j = (i + 1) % hull.length;
    hullArea2 += hull[i].x * hull[j].y - hull[j].x * hull[i].y;
  }
  hullArea2 = Math.abs(hullArea2);

  if (totalArea2 !== hullArea2) return 'area sum mismatch';

  return result;
};
