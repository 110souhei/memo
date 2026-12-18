module.exports = (input, result) => {
  const { c, r, p } = input;
  const [cx, cy] = c;
  const n = p.length;
  const strips = 20000;
  const width = (2 * r) / strips;
  let area = 0.0;

  for (let i = 0; i < strips; i++) {
    const x = cx - r + (i + 0.5) * width;
    const dx = x - cx;
    const h = Math.sqrt(r * r - dx * dx);
    const circleYMin = cy - h;
    const circleYMax = cy + h;

    const ys = [];
    for (let j = 0; j < n; j++) {
      const [x1, y1] = p[j];
      const [x2, y2] = p[(j + 1) % n];
      const a = x1 > x;
      const b = x2 > x;
      if (a !== b) {
        // intersect vertical line x with edge
        const t = (x - x1) / (x2 - x1);
        ys.push(y1 + (y2 - y1) * t);
      }
    }

    if (ys.length === 0) continue;
    ys.sort((a, b) => a - b);
    for (let k = 0; k + 1 < ys.length; k += 2) {
      const a = ys[k];
      const b = ys[k + 1];
      const interMin = Math.max(a, circleYMin);
      const interMax = Math.min(b, circleYMax);
      if (interMax > interMin) {
        area += (interMax - interMin) * width;
      }
    }
  }

  return Math.abs(result - area) > 0.02 ? area : result;
};
