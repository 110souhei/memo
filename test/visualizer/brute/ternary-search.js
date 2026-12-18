module.exports = f => {
    if (!Array.isArray(f)) return 'invalid input';
    if (f.length === 0) return 'invalid input';
    let min = f[0];
    for (let i = 1; i < f.length; i++) {
        const v = f[i];
        if (typeof v !== 'number') return 'invalid input';
        if (v < min) min = v;
    }
    return min;
};
