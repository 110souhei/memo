module.exports = (input, result) => {
    const n = input.n
    const edges = input.edges
    const deg = new Array(n).fill(0)
    const edgeCount = new Map()
    for (const { u, v } of edges) {
        deg[u]++
        deg[v]++
        const key = u < v ? `${u}|${v}` : `${v}|${u}`
        edgeCount.set(key, (edgeCount.get(key) || 0) + 1)
    }
    const odd = deg.filter(d => d % 2).length
    const vertsWithEdge = []
    for (let i = 0; i < n; i++) if (deg[i]) vertsWithEdge.push(i)
    const hasEdge = vertsWithEdge.length > 0
    // connectivity check
    let connected = true
    if (hasEdge) {
        const seen = new Set()
        const stack = [vertsWithEdge[0]]
        seen.add(stack[0])
        while (stack.length) {
            const v = stack.pop()
            for (const { u, v: w } of edges) {
                const to = u === v ? w : u
                if (deg[to] && !seen.has(to)) {
                    seen.add(to)
                    stack.push(to)
                }
            }
        }
        connected = seen.size === vertsWithEdge.length
    }
    const exists = (!hasEdge) || (connected && (odd === 0 || odd === 2))
    if (result === null) {
        return exists ? 'expected non-null trail, got null' : null
    }
    if (!Array.isArray(result)) {
        return `result should be array or null, got ${typeof result}`
    }
    if (result.length !== edges.length + 1) {
        return `length mismatch: expected ${edges.length + 1}, got ${result.length}`
    }
    const remaining = new Map(edgeCount)
    for (let i = 0; i < result.length - 1; i++) {
        const a = result[i]
        const b = result[i + 1]
        if (a < 0 || a >= n || b < 0 || b >= n) {
            return `vertex out of range: ${a} or ${b}`
        }
        const key = a < b ? `${a}|${b}` : `${b}|${a}`
        if (!remaining.has(key) || remaining.get(key) === 0) {
            return `edge (${a},${b}) missing or used too many times`
        }
        remaining.set(key, remaining.get(key) - 1)
    }
    for (const [k, c] of remaining) {
        if (c !== 0) {
            return `edge ${k} used ${edgeCount.get(k) - c} times, expected ${edgeCount.get(k)}`
        }
    }
    return result
}
