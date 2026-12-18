module.exports = (input, result) => {
    const n = input.n
    const edges = input.edges
    const reach = Array.from({ length: n }, () => Array(n).fill(false))
    edges.forEach((e, i) => {
        if (e.u >= 0 && e.u < n && e.v >= 0 && e.v < n) {
            reach[e.u][e.v] = true
        }
    })
    for (let k = 0; k < n; ++k) {
        for (let i = 0; i < n; ++i) {
            if (!reach[i][k]) continue
            for (let j = 0; j < n; ++j) {
                if (reach[k][j]) reach[i][j] = true
            }
        }
    }
    let cycleExists = false
    for (let i = 0; i < n; ++i) {
        if (reach[i][i]) {
            cycleExists = true
            break
        }
    }
    if (result === null) {
        if (cycleExists) return 'cycle expected but result is null'
        return null
    }
    if (!Array.isArray(result)) return 'result is not an array'
    if (result.length === 0) return 'result array is empty'
    const seenIdx = new Set()
    for (let i = 0; i < result.length; ++i) {
        const idx = result[i]
        if (!Number.isInteger(idx) || idx < 0 || idx >= edges.length) {
            return 'edge index out of bounds'
        }
        if (seenIdx.has(idx)) return 'duplicate edge index'
        seenIdx.add(idx)
    }
    for (let i = 0; i < result.length; ++i) {
        const e1 = edges[result[i]]
        const e2 = edges[result[(i + 1) % result.length]]
        if (e1.v !== e2.u) {
            return `edge sequence does not connect at position ${i}`
        }
    }
    if (edges[result[result.length - 1]].v !== edges[result[0]].u) {
        return 'cycle not closed'
    }
    const seenVer = new Set()
    for (let i = 0; i < result.length; ++i) {
        const u = edges[result[i]].u
        if (seenVer.has(u)) return 'vertex repeated'
        seenVer.add(u)
    }
    return result
}
