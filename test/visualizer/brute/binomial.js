module.exports = input => {
    const N = input.N;
    const p = input.p;
    const mod = BigInt(p);
    const result = [];
    for (const [n, k] of input.queries) {
        if (k < 0 || k > n) {
            result.push(0);
            continue;
        }
        const kk = Math.min(k, n - k);
        let val = 1n;
        for (let i = 1; i <= kk; i++) {
            val = (val * BigInt(n - kk + i)) / BigInt(i);
        }
        result.push(Number(val % mod));
    }
    return result;
};
