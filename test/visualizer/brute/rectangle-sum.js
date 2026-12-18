module.exports = input => {
    const { points, queries } = input
    const sums = []
    for (const q of queries) {
        const [l, d, r, u] = q
        let sum = 0
        for (const p of points) {
            const [x, y, w] = p
            if (x >= l && x < r && y >= d && y < u) sum += w
        }
        sums.push(sum)
    }
    return sums
}
