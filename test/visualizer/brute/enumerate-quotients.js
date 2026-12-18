module.exports = input => {
  const N = input.N;
  const seen = new Set();
  let sum = 0;
  for (let i = 1; i <= N; i++) {
    const q = Math.floor(N / i);
    sum += q;
    seen.add(q);
  }
  return { count: seen.size, sum };
};
