module.exports = ({ a, b }) => {
  const n = a.length;
  const c = Array(n).fill(0);

  const gcd = (x, y) => {
    while (y !== 0) {
      const t = x % y;
      x = y;
      y = t;
    }
    return x;
  };

  for (let i = 0; i < n; i++) {
    const ai = a[i];
    for (let j = 0; j < n; j++) {
      const gj = gcd(i + 1, j + 1);
      c[gj - 1] += ai * b[j];
    }
  }
  return c;
};
