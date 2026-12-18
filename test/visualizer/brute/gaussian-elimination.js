function gcd(a, b) {
  while (b !== 0n) {
    const t = b;
    b = a % b;
    a = t;
  }
  return a;
}

function determinant(mat) {
  const m = mat.length;
  if (m === 1) return BigInt(mat[0][0]);
  let res = 0n;
  for (let col = 0; col < m; col++) {
    const sub = [];
    for (let i = 1; i < m; i++) {
      const row = [];
      for (let j = 0; j < m; j++) {
        if (j === col) continue;
        row.push(BigInt(mat[i][j]));
      }
      sub.push(row);
    }
    const sign = col % 2 === 0 ? 1n : -1n;
    res += sign * BigInt(mat[0][col]) * determinant(sub);
  }
  return res;
}

function chooseComb(total, k, callback) {
  const comb = Array(k);
  function rec(start, depth) {
    if (depth === k) {
      callback(comb.slice());
      return;
    }
    for (let i = start; i < total; i++) {
      comb[depth] = i;
      rec(i + 1, depth + 1);
    }
  }
  rec(0, 0);
}

function rankMatrix(mat) {
  const rows = mat.length;
  const cols = mat[0].length;
  const maxK = Math.min(rows, cols);
  for (let k = maxK; k >= 1; k--) {
    let found = false;
    chooseComb(rows, k, (rowInds) => {
      if (found) return;
      chooseComb(cols, k, (colInds) => {
        if (found) return;
        const sub = [];
        for (const rIdx of rowInds) {
          const row = [];
          for (const cIdx of colInds) {
            row.push(BigInt(mat[rIdx][cIdx]));
          }
          sub.push(row);
        }
        if (determinant(sub) !== 0n) {
          found = true;
        }
      });
    });
    if (found) return k;
  }
  return 0;
}

module.exports = ({ n, a }) => {
  const coeff = a.map(row => row.slice(0, n).map(v => BigInt(v)));
  const rhs = a.map(row => BigInt(row[n]));
  const augmented = a.map(row => row.map(v => BigInt(v)));

  const rank = rankMatrix(coeff);
  const rankAll = rankMatrix(augmented);

  let kind, x = null;
  if (rankAll > rank) {
    kind = 'none';
  } else if (rank === n) {
    kind = 'one';
  } else {
    kind = 'many';
  }

  if (kind === 'one') {
    const detFull = determinant(coeff);
    const fractions = [];
    for (let i = 0; i < n; i++) {
      const matI = coeff.map((row, rIdx) => {
        const newRow = [...row];
        newRow[i] = rhs[rIdx];
        return newRow;
      });
      const num = determinant(matI);
      const den = detFull;
      const absNum = num >= 0n ? num : -num;
      const absDen = den >= 0n ? den : -den;
      const g = gcd(absNum, absDen);
      const sn = num / g;
      const sd = den / g;
      const sign = sd < 0n ? -1n : 1n;
      const numerator = sn * sign;
      const denominator = sd * sign;
      const str = denominator === 1n
        ? numerator.toString()
        : `${numerator.toString()}/${denominator.toString()}`;
      fractions.push(str);
    }
    x = fractions;
  }

  return { rank, kind, x };
};
