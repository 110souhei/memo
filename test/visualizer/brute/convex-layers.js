module.exports = input => {
  const result = new Array(input.length).fill(0);
  let pts = input.map((p, i) => ({ x: p[0], y: p[1], idx: i }));
  let layer = 1;

  while (pts.length > 0) {
    const hullIdx = new Set();
    const len = pts.length;

    for (let i = 0; i < len; i++) {
      const p = pts[i];

      if (len === 1) {
        hullIdx.add(p.idx);
        continue;
      }

      let boundaryFound = false;

      for (let j = 0; j < len; j++) {
        if (j === i) continue;
        const q = pts[j];
        let allPos = true;
        let allNeg = true;

        for (let k = 0; k < len; k++) {
          const r = pts[k];
          const cr = (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);

          if (cr > 0) allNeg = false;
          else if (cr < 0) allPos = false;

          if (!allPos && !allNeg) break;
        }

        if (allPos || allNeg) {
          boundaryFound = true;
          break;
        }
      }

      if (boundaryFound) {
        hullIdx.add(p.idx);
      }
    }

    const newPts = [];
    for (const p of pts) {
      if (hullIdx.has(p.idx)) {
        result[p.idx] = layer;
      } else {
        newPts.push(p);
      }
    }

    pts = newPts;
    layer++;
  }

  return result;
};
