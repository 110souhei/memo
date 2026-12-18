module.exports = input => {
    const { c, h } = input;
    const n = h.length;
    const d = new Array(n);
    d[0] = 0;
    for (let j = 1; j < n; j++) {
        let best = Infinity;
        for (let i = 0; i < j; i++) {
            const diff = h[j] - h[i];
            const cost = d[i] + diff * diff + c;
            if (cost < best) best = cost;
        }
        d[j] = best;
    }
    return d;
};
