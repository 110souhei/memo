module.exports = input => {
    const { t, s } = input;
    const result = [];
    const n = t.length;
    const m = s.length;
    if (m === 0) return result;
    for (let p = 0; p <= n - m; p++) {
        if (t.slice(p, p + m) === s) result.push(p);
    }
    return result;
};
