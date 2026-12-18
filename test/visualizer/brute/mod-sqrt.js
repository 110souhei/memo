module.exports = input => {
  const { a, p } = input
  const aMod = ((a % p) + p) % p
  for (let x = 0; x < p; ++x) {
    if ((x * x) % p === aMod) return x
  }
  return -1
}
