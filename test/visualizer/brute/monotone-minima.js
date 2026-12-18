module.exports = input => {
    const { p, q, w } = input;
    const n = p.length;
    const m = q.length;
    const result = new Array(n);
    for (let i = 0; i < n; i++) {
        let best = Infinity;
        let bestJ = -1;
        for (let j = 0; j < m; j++) {
            const val = (p[i] - q[j]) * (p[i] - q[j]) + w[j];
            if (val < best) {
                best = val;
                bestJ = j;
            }
        }
        result[i] = bestJ;
    }
    return result;
};
