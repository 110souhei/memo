module.exports = input => {
    const { n, k, p } = input;
    const mod = BigInt(p);
    const binom = (n, k) => {
        if (k < 0 || k > n) return 0n;
        const kk = k > n - k ? n - k : k;
        let res = 1n;
        for (let i = 1; i <= kk; i++) {
            res = res * BigInt(n - kk + i) / BigInt(i);
        }
        return res;
    };
    const val = binom(n, k);
    return Number(val % mod);
};
