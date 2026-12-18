module.exports = input => {
    const f = input;
    const n = f.length;
    const mod = 97;
    const g = [];

    // Find g[0] such that g[0] * f[0] ≡ 1 (mod 97)
    let g0 = null;
    for (let inv = 1; inv < mod; inv++) {
        if ((f[0] * inv) % mod === 1) {
            g0 = inv;
            break;
        }
    }
    if (g0 === null) return 'no inverse for f[0]';

    g[0] = g0;
    for (let i = 1; i < n; i++) {
        let sum = 0;
        for (let j = 1; j <= i; j++) {
            sum += f[j] * g[i - j];
            sum %= mod;
        }
        let gi = (-sum * g0) % mod;
        if (gi < 0) gi += mod;
        g[i] = gi;
    }
    return g;
};
