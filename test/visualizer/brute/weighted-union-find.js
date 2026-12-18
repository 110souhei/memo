module.exports = input => {
  const { n, queries } = input;

  const parent = new Array(n).fill(-1);
  const find = x => {
    while (parent[x] >= 0) {
      if (parent[parent[x]] >= 0) parent[x] = parent[parent[x]];
      x = parent[x];
    }
    return x;
  };
  const uniteSet = (a, b) => {
    let ra = find(a), rb = find(b);
    if (ra === rb) return false;
    if (parent[ra] > parent[rb]) [ra, rb] = [rb, ra];
    parent[ra] += parent[rb];
    parent[rb] = ra;
    return true;
  };

  const edges = Array.from({ length: n }, () => []);
  const answers = [];

  for (const q of queries) {
    const { kind, args } = q;
    if (kind === 'unite') {
      const [u, v, w] = args;
      if (uniteSet(u, v)) {
        edges[u].push([v, w]);
        edges[v].push([u, -w]);
      }
    } else if (kind === 'diff') {
      const [u, v] = args;
      if (find(u) !== find(v)) {
        answers.push(null);
        continue;
      }
      const queue = [u];
      const visited = new Array(n).fill(false);
      const dist = new Array(n).fill(0);
      visited[u] = true;
      let found = false;
      while (queue.length && !found) {
        const cur = queue.shift();
        const d = dist[cur];
        if (cur === v) {
          answers.push(d);
          found = true;
          break;
        }
        for (const [to, w] of edges[cur]) {
          if (!visited[to]) {
            visited[to] = true;
            dist[to] = d + w;
            queue.push(to);
          }
        }
      }
      if (!found) answers.push(null);
    }
  }

  return answers;
};
