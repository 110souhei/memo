module.exports = N => {
  if (N < 1) return 0;
  const gcd = (a, b) => {
    while (b) {
      const t = a % b;
      a = b;
      b = t;
    }
    return a;
  };
  let total = 0;
  for (let b = 1; b <= N; b++) {
    for (let a = 1; a <= b; a++) {
      if (gcd(a, b) === 1) total++;
    }
  }
  return total;
};
