module.exports = input => {
  const parent = input.parent;
  const n = parent.length;
  const children = Array.from({ length: n }, () => []);

  let root = -1;
  for (let i = 0; i < n; i++) {
    const p = parent[i];
    if (p === -1) {
      root = i;
    } else {
      children[p].push(i);
    }
  }

  const canon = Array(n);
  const visited = new Array(n).fill(false);

  const dfs = node => {
    if (visited[node]) return '';
    visited[node] = true;
    const childStrs = [];
    for (const ch of children[node]) {
      childStrs.push(dfs(ch));
    }
    childStrs.sort();
    const str = '(' + childStrs.join('') + ')';
    canon[node] = str;
    return str;
  };

  if (root === -1) {
    // If no explicit root, pick first node arbitrarily
    root = 0;
  }
  dfs(root);

  const minByCanonical = {};
  for (let i = 0; i < n; i++) {
    const c = canon[i];
    if (minByCanonical[c] === undefined || i < minByCanonical[c]) {
      minByCanonical[c] = i;
    }
  }

  const result = Array(n);
  for (let i = 0; i < n; i++) {
    result[i] = minByCanonical[canon[i]];
  }
  return result;
};
