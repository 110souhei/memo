module.exports = input => {
  const n = input.length;
  if (n === 0) return 0;
  const dp = new Array(n).fill(1);
  for (let i = 0; i < n; i++) {
    for (let j = 0; j < i; j++) {
      if (input[j] < input[i]) {
        dp[i] = Math.max(dp[i], dp[j] + 1);
      }
    }
  }
  let ans = 0;
  for (let i = 0; i < n; i++) {
    if (dp[i] > ans) ans = dp[i];
  }
  return ans;
};
