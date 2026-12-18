module.exports = input => {
  const N = input
  const ways = new Array(N + 1).fill(0)
  ways[0] = 1
  for (let part = 1; part <= N; part++) {
    for (let s = part; s <= N; s++) {
      ways[s] += ways[s - part]
    }
  }
  return ways
}
