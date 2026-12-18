module.exports = input => {
  const { a, queries } = input;
  const n = a.length;
  const adj = Array.from({ length: n }, () => new Set());

  const results = [];

  const findPath = (u, v) => {
    const stack = [[u, [u]]];
    const visited = new Set([u]);

    while (stack.length) {
      const [node, path] = stack.pop();
      if (node === v) return path;
      for (const nb of adj[node]) {
        if (!visited.has(nb)) {
          visited.add(nb);
          stack.push([nb, [...path, nb]]);
        }
      }
    }
    return null;
  };

  for (const q of queries) {
    const { kind, args } = q;
    if (kind === 'link') {
      const [u, v] = args;
      adj[u].add(v);
      adj[v].add(u);
    } else if (kind === 'cut') {
      const [u, v] = args;
      adj[u].delete(v);
      adj[v].delete(u);
    } else if (kind === 'sum') {
      const [u, v] = args;
      const path = findPath(u, v);
      let sum = 0;
      if (path) {
        for (const node of path) sum += a[node];
      }
      results.push(sum);
    }
  }
  return results;
};
