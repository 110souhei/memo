module.exports = input => {
    const { s, t } = input;
    const n = s.length, m = t.length;
    const memo = new Array(n + 1);
    for (let i = 0; i <= n; i++) {
        memo[i] = new Array(m + 1).fill(-1);
    }

    const f = (i, j) => {
        if (i === 0 || j === 0) return 0;
        const val = memo[i][j];
        if (val !== -1) return val;
        if (s[i - 1] === t[j - 1]) {
            memo[i][j] = 1 + f(i - 1, j - 1);
        } else {
            memo[i][j] = Math.max(f(i - 1, j), f(i, j - 1));
        }
        return memo[i][j];
    };

    let i = n, j = m;
    const result = [];
    while (i > 0 && j > 0) {
        if (s[i - 1] === t[j - 1]) {
            result.push(s[i - 1]);
            i--;
            j--;
        } else if (f(i - 1, j) >= f(i, j - 1)) {
            i--;
        } else {
            j--;
        }
    }
    return result.reverse().join('');
};
