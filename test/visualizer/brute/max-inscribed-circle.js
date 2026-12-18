module.exports = (input, result) => {
    const verts = input;
    function computeMinDist(x, y) {
        let minVal = Infinity;
        const n = verts.length;
        for (let i = 0; i < n; i++) {
            const [xi, yi] = verts[i];
            const [xj, yj] = verts[(i + 1) % n];
            const cross = (xj - xi) * (y - yi) - (yj - yi) * (x - xi);
            const len = Math.hypot(xj - xi, yj - yi);
            const dist = cross / len;
            if (dist < minVal) minVal = dist;
        }
        return minVal;
    }
    function innerSearch(x) {
        let l = 0, r = 20;
        for (let i = 0; i < 100; i++) {
            const m1 = (2 * l + r) / 3;
            const m2 = (l + 2 * r) / 3;
            const f1 = computeMinDist(x, m1);
            const f2 = computeMinDist(x, m2);
            if (f1 < f2) l = m1; else r = m2;
        }
        const bestY = (l + r) / 2;
        const bestF = computeMinDist(x, bestY);
        return { bestY, bestF };
    }
    function outerSearch() {
        let l = 0, r = 20;
        for (let i = 0; i < 100; i++) {
            const m1 = (2 * l + r) / 3;
            const m2 = (l + 2 * r) / 3;
            const r1 = innerSearch(m1);
            const r2 = innerSearch(m2);
            if (r1.bestF < r2.bestF) l = m1; else r = m2;
        }
        const x = (l + r) / 2;
        const res = innerSearch(x);
        return { bestF: res.bestF };
    }
    const best = outerSearch().bestF;
    if (Math.abs(result - best) > 1e-4) return best.toString();
    return result;
};
