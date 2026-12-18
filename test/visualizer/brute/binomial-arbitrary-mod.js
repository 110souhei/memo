module.exports = input => {
    const { n, k, m } = input
    if (m === 0) return 0
    if (k < 0 || k > n) return 0
    const C = new Array(n + 1).fill(0n)
    C[0] = 1n
    for (let i = 1; i <= n; i++) {
        for (let j = i; j >= 1; j--) {
            C[j] = C[j] + C[j - 1]
        }
    }
    const binom = C[k]
    return Number(binom % BigInt(m))
}
