module.exports = input => {
    const { n, edges } = input
    const INF = Number.POSITIVE_INFINITY
    const dist = Array.from({ length: n }, () => Array(n).fill(INF))
    for (let i = 0; i < n; ++i) dist[i][i] = 0
    for (const { u, v, w } of edges) {
        if (w < dist[u][v]) dist[u][v] = w
    }
    for (let k = 0; k < n; ++k) {
        for (let i = 0; i < n; ++i) {
            if (dist[i][k] === INF) continue
            for (let j = 0; j < n; ++j) {
                const newDist = dist[i][k] + dist[k][j]
                if (newDist < dist[i][j]) dist[i][j] = newDist
            }
        }
    }
    for (let k = 0; k < n; ++k) {
        if (dist[0][k] !== INF && dist[k][k] < 0) return null
    }
    const res = Array(n)
    for (let v = 0; v < n; ++v) {
        const d = dist[0][v]
        res[v] = d === INF ? null : d
    }
    return res
}
