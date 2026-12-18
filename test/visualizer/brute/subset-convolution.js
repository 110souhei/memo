module.exports = input => {
  const f = input.f;
  const g = input.g;
  const n = Math.log2(f.length);
  const size = 1 << n;
  const res = new Array(size);
  for (let s = 0; s < size; ++s) {
    let sum = 0;
    let t = s;
    while (true) {
      sum += f[t] * g[s ^ t];
      if (t === 0) break;
      t = (t - 1) & s;
    }
    res[s] = sum;
  }
  return res;
};
