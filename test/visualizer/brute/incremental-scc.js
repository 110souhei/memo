module.exports = function (input) {
  const n = input.n;
  const edges = input.edges || [];
  const M = edges.length;
  const results = new Array(M);

  // helper: BFS/DFS to check reachability (zero-step allowed if start===target)
  function reachable(adj, start, target) {
    if (start === target) return true;
    const visited = new Uint8Array(n);
    const stack = [start];
    visited[start] = 1;
    while (stack.length) {
      const v = stack.pop();
      for (const w of adj[v]) {
        if (!visited[w]) {
          if (w === target) return true;
          visited[w] = 1;
          stack.push(w);
        }
      }
    }
    return false;
  }

  for (let i = 0; i < M; i++) {
    const { u, v } = edges[i];
    let answer = M; // default if no SCC found
    for (let t = i; t < M; t++) {
      // build adjacency for 0..t
      const adj = Array.from({ length: n }, () => []);
      const revAdj = Array.from({ length: n }, () => []);
      for (let k = 0; k <= t; k++) {
        const e = edges[k];
        if (e) {
          adj[e.u].push(e.v);
          revAdj[e.v].push(e.u);
        }
      }
      if (reachable(adj, u, v) && reachable(adj, v, u)) {
        answer = t;
        break;
      }
    }
    results[i] = answer;
  }

  return results;
};
