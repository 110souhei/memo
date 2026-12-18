module.exports = input => {
  const n = input.length;
  const arr = new Array(n);
  for (let i = 0; i < n; ++i) {
    const [x, y] = input[i];
    const angle = Math.atan2(y, x);
    arr[i] = { idx: i, angle };
  }
  arr.sort((a, b) => {
    const diff = a.angle - b.angle;
    if (Math.abs(diff) < 1e-9) return a.idx - b.idx;
    return diff;
  });
  const res = new Array(n);
  for (let i = 0; i < n; ++i) res[i] = arr[i].idx;
  return res;
};
