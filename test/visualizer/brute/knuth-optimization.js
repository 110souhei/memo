module.exports = input => {
  const a = input, n = a.length;

  const pref = new Array(n + 1).fill(0);
  for (let i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];

  const sum = (l, r) => pref[r] - pref[l];

  const dp = Array.from({ length: n + 1 }, () => new Array(n + 1).fill(0));
  for (let len = 2; len <= n; len++) {
    for (let l = 0; l + len <= n; l++) {
      const r = l + len;
      let best = Infinity;
      for (let k = l + 1; k < r; k++) {
        const val = dp[l][k] + dp[k][r] + sum(l, r);
        if (val < best) best = val;
      }
      dp[l][r] = best;
    }
  }
  return dp[0][n];
};
