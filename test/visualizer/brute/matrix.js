module.exports = ({ N, a }) => {
  const MOD = 998244353n;
  const n = a.length;

  // Identity matrix
  const identity = (size) => {
    const id = Array.from({ length: size }, (_) => Array(size).fill(0n));
    for (let i = 0; i < size; i++) id[i][i] = 1n;
    return id;
  };

  // Matrix multiplication
  const multiply = (A, B) => {
    const rowsA = A.length;
    const colsA = A[0].length;
    const colsB = B[0].length;
    const res = Array.from({ length: rowsA }, (_) => Array(colsB).fill(0n));

    for (let i = 0; i < rowsA; i++) {
      for (let k = 0; k < colsA; k++) {
        const aik = A[i][k];
        if (aik === 0n) continue;
        for (let j = 0; j < colsB; j++) {
          res[i][j] = (res[i][j] + aik * B[k][j]) % MOD;
        }
      }
    }
    return res;
  };

  // Convert input numbers to BigInt
  const matA = a.map(row => row.map(v => BigInt(v)));

  let result = identity(n);

  for (let i = 0; i < N; i++) {
    result = multiply(result, matA);
  }

  // Convert back to Numbers
  return result.map(row => row.map(v => Number(v)));
};
