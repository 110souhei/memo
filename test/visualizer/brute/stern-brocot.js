module.exports = ({ p, q }) => {
  if (!Number.isInteger(p) || !Number.isInteger(q) || p <= 0 || q <= 0) {
    return 'invalid input';
  }
  let res = '';
  let steps = 0;
  while (p !== q) {
    if (steps++ > 1000000) {
      return 'loop did not terminate';
    }
    if (p > q) {
      res += 'R';
      p -= q;
    } else {
      res += 'L';
      q -= p;
    }
  }
  return res;
};
