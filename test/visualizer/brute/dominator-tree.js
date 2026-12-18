module.exports = input => {
  const n = input.n
  const edges = input.edges
  const adj = Array.from({ length: n }, () => [])
  for (const e of edges) {
    adj[e.u].push(e.v)
  }

  // BFS from root 0 on original graph
  const origReach = new Uint8Array(n)
  const queue0 = [0]
  origReach[0] = 1
  let qi0 = 0
  while (qi0 < queue0.length) {
    const u = queue0[qi0++]
    for (const v of adj[u]) {
      if (!origReach[v]) {
        origReach[v] = 1
        queue0.push(v)
      }
    }
  }

  // reachAfterDelete[x][v] = 1 if v reachable from 0 when x removed
  const reachAfterDelete = Array.from({ length: n }, () => new Uint8Array(n))
  for (let del = 0; del < n; del++) {
    if (del === 0) continue // 0 removed => nothing reachable
    const visited = reachAfterDelete[del]
    const q = [0]
    visited[0] = 1
    let qi = 0
    while (qi < q.length) {
      const u = q[qi++]
      for (const v of adj[u]) {
        if (v === del || visited[v]) continue
        visited[v] = 1
        q.push(v)
      }
    }
  }

  // Build dominator sets
  const dominators = Array.from({ length: n }, () => [])
  for (let v = 0; v < n; v++) {
    if (!origReach[v]) continue // unreachable
    for (let x = 0; x < n; x++) {
      if (x === v) continue
      if (!reachAfterDelete[x][v]) {
        dominators[v].push(x)
      }
    }
  }

  // Compute dominator counts
  const domCount = new Uint32Array(n)
  for (let i = 0; i < n; i++) {
    domCount[i] = dominators[i].length
  }

  // Compute idoms
  const idom = new Int32Array(n)
  for (let i = 0; i < n; i++) idom[i] = -1
  idom[0] = 0
  for (let v = 1; v < n; v++) {
    if (!origReach[v]) continue
    let best = -1
    let bestCount = -1
    for (const x of dominators[v]) {
      if (domCount[x] > bestCount) {
        bestCount = domCount[x]
        best = x
      }
    }
    idom[v] = best
  }

  return Array.from(idom)
}
