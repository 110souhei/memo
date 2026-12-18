module.exports = input => {
  const arr = [];
  const res = [];
  for (const q of input.queries) {
    const { kind, args } = q;
    if (kind === 'add' || kind === 'push') {
      arr.push(...args);
    } else if (kind === 'popmin') {
      if (arr.length === 0) continue;
      const min = Math.min(...arr);
      const idx = arr.indexOf(min);
      res.push(min);
      arr.splice(idx, 1);
    } else if (kind === 'popmax') {
      if (arr.length === 0) continue;
      const max = Math.max(...arr);
      const idx = arr.indexOf(max);
      res.push(max);
      arr.splice(idx, 1);
    }
  }
  return res;
};
