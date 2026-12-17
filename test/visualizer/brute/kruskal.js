module.exports = input => {
    const { n, edges } = input
    const adj = Array.from({ length: n }, () => [])
    for (const { u, v, w } of edges) {
        adj[u].push({ to: v, w })
        adj[v].push({ to: u, w })
    }

    const visited = Array(n).fill(false)
    let total = 0

    for (let start = 0; start < n; start++) {
        if (visited[start]) continue
        visited[start] = true
        while (true) {
            let best = null
            let bestTo = -1
            for (let u = 0; u < n; u++) {
                if (!visited[u]) continue
                for (const e of adj[u]) {
                    if (!visited[e.to]) {
                        if (best === null || e.w < best) {
                            best = e.w
                            bestTo = e.to
                        }
                    }
                }
            }
            if (best === null) break
            total += best
            visited[bestTo] = true
        }
    }

    return total
}
