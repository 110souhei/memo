module.exports = input => {
  const n = input.length;
  const seen = new Set();
  for (let i = 0; i < n; ++i) {
    for (let j = i; j < n; ++j) {
      const sub = input.slice(i, j + 1);
      if (sub === sub.split('').reverse().join('')) {
        seen.add(sub);
      }
    }
  }
  return seen.size;
};
