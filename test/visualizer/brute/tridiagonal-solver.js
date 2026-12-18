module.exports = input => {
    const n = input.length;
    const aArr = [], bArr = [], cArr = [], dArr = [];
    for (const row of input) {
        const [a, b, c, d] = row;
        aArr.push(a);
        bArr.push(b);
        cArr.push(c);
        dArr.push(d);
    }
    const cp = new Array(n);
    const dp = new Array(n);
    if (Math.abs(bArr[0]) < 1e-12) return gaussianElimination();
    cp[0] = cArr[0] / bArr[0];
    dp[0] = dArr[0] / bArr[0];
    for (let i = 1; i < n; i++) {
        const denom = bArr[i] - aArr[i] * cp[i - 1];
        if (Math.abs(denom) < 1e-12) return gaussianElimination();
        cp[i] = i < n - 1 ? cArr[i] / denom : 0;
        dp[i] = (dArr[i] - aArr[i] * dp[i - 1]) / denom;
    }
    const x = new Array(n);
    x[n - 1] = dp[n - 1];
    for (let i = n - 2; i >= 0; i--) {
        x[i] = dp[i] - cp[i] * x[i + 1];
    }
    for (let i = 0; i < n; i++) {
        let sum = 0;
        if (i > 0) sum += aArr[i] * x[i - 1];
        sum += bArr[i] * x[i];
        if (i < n - 1) sum += cArr[i] * x[i + 1];
        if (Math.abs(sum - dArr[i]) > 1e-6 || !Number.isFinite(x[i])) {
            return gaussianElimination();
        }
    }
    return x;
    function gaussianElimination() {
        const A = Array.from({ length: n }, () => Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            if (i > 0) A[i][i - 1] = aArr[i];
            A[i][i] = bArr[i];
            if (i < n - 1) A[i][i + 1] = cArr[i];
        }
        const b = dArr.slice();
        for (let i = 0; i < n; i++) {
            let maxRow = i;
            for (let r = i + 1; r < n; r++) {
                if (Math.abs(A[r][i]) > Math.abs(A[maxRow][i])) maxRow = r;
            }
            if (Math.abs(A[maxRow][i]) < 1e-12) continue;
            [A[i], A[maxRow]] = [A[maxRow], A[i]];
            [b[i], b[maxRow]] = [b[maxRow], b[i]];
            for (let r = i + 1; r < n; r++) {
                const factor = A[r][i] / A[i][i];
                for (let c = i; c < n; c++) A[r][c] -= factor * A[i][c];
                b[r] -= factor * b[i];
            }
        }
        const sol = new Array(n).fill(0);
        for (let i = n - 1; i >= 0; i--) {
            let sum = b[i];
            for (let c = i + 1; c < n; c++) sum -= A[i][c] * sol[c];
            sol[i] = sum / A[i][i];
        }
        return sol;
    }
};
