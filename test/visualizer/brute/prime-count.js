module.exports = input => {
  // Ensure the input is a number
  const N = typeof input === 'number' ? input : Number(input);
  if (isNaN(N) || N < 0) return 0;

  const isPrime = (x) => {
    if (x < 2) return false;
    if (x === 2) return true;
    if (x % 2 === 0) return false;
    const limit = Math.floor(Math.sqrt(x));
    for (let d = 3; d <= limit; d += 2) {
      if (x % d === 0) return false;
    }
    return true;
  };

  let count = 0;
  for (let i = 2; i <= N; i++) {
    if (isPrime(i)) count++;
  }
  return count;
};
