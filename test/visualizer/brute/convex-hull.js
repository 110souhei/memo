module.exports = input => {
  const points = input;
  const n = points.length;
  if (n <= 1) return points.slice();

  // Find starting point: smallest x, then y
  let startIdx = 0;
  for (let i = 1; i < n; i++) {
    const [x, y] = points[i];
    const [sx, sy] = points[startIdx];
    if (x < sx || (x === sx && y < sy)) startIdx = i;
  }
  const start = points[startIdx];

  // Check if all points are collinear
  let secondIdx = -1;
  for (let i = 0; i < n; i++) {
    if (i !== startIdx) {
      secondIdx = i;
      break;
    }
  }

  const [ax, ay] = start;
  const [bx, by] = points[secondIdx];
  const dx1 = bx - ax;
  const dy1 = by - ay;

  let allCollinear = true;
  for (let i = 0; i < n; i++) {
    if (i === startIdx || i === secondIdx) continue;
    const [cx, cy] = points[i];
    const dx = cx - ax;
    const dy = cy - ay;
    if (dx1 * dy - dy1 * dx !== 0) {
      allCollinear = false;
      break;
    }
  }

  if (allCollinear) {
    let minIdx = 0, maxIdx = 0;
    for (let i = 1; i < n; i++) {
      const [x, y] = points[i];
      const [mx, my] = points[minIdx];
      const [Mx, My] = points[maxIdx];
      if (x < mx || (x === mx && y < my)) minIdx = i;
      if (x > Mx || (x === Mx && y > My)) maxIdx = i;
    }
    return [points[minIdx], points[maxIdx]];
  }

  const hull = [start];
  let currentIdx = startIdx;

  while (true) {
    let nextIdx = -1;
    const currentPoint = points[currentIdx];
    for (let i = 0; i < n; i++) {
      if (i === currentIdx) continue;
      if (nextIdx === -1) {
        nextIdx = i;
        continue;
      }
      const orientation =
        (points[nextIdx][0] - currentPoint[0]) * (points[i][1] - currentPoint[1]) -
        (points[nextIdx][1] - currentPoint[1]) * (points[i][0] - currentPoint[0]);
      if (orientation < 0) {
        nextIdx = i;
      } else if (orientation === 0) {
        const dx1 = points[nextIdx][0] - currentPoint[0];
        const dy1 = points[nextIdx][1] - currentPoint[1];
        const dx2 = points[i][0] - currentPoint[0];
        const dy2 = points[i][1] - currentPoint[1];
        const dist1 = dx1 * dx1 + dy1 * dy1;
        const dist2 = dx2 * dx2 + dy2 * dy2;
        if (dist2 > dist1) nextIdx = i;
      }
    }
    if (nextIdx === startIdx) break;
    hull.push(points[nextIdx]);
    currentIdx = nextIdx;
  }

  return hull;
};
