module.exports = function(input) {
  const { a, queries } = input;
  const n = a.length;
  const m = a[0] ? a[0].length : 0;
  const res = [];
  for (const q of queries) {
    const [r1, r2, c1, c2] = q.args || q;
    let min = Infinity;
    for (let r = r1; r < r2; ++r) {
      for (let c = c1; c < c2; ++c) {
        if (a[r][c] < min) min = a[r][c];
      }
    }
    res.push(min);
  }
  return res;
};
