module.exports = (input, result) => {
    const n = input.length;
    if (n === 0) {
        if (!Array.isArray(result) || result.length !== 0) return [0];
        return result;
    }
    // Build linear system
    const A = Array.from({ length: n }, () => Array(n).fill(0));
    const b = Array(n).fill(0);
    // m[0] = 0
    A[0][0] = 1;
    b[0] = 0;
    // inner equations
    for (let i = 1; i <= n - 2; i++) {
        const xPrev = input[i - 1][0];
        const xCurr = input[i][0];
        const xNext = input[i + 1][0];
        const yPrev = input[i - 1][1];
        const yCurr = input[i][1];
        const yNext = input[i + 1][1];
        const hPrev = xCurr - xPrev;
        const hCur = xNext - xCurr;
        const sPrev = (yCurr - yPrev) / hPrev;
        const sCur = (yNext - yCurr) / hCur;
        const coeff0 = hPrev;
        const coeff1 = 2 * (hPrev + hCur);
        const coeff2 = hCur;
        A[i][i - 1] = coeff0;
        A[i][i] = coeff1;
        A[i][i + 1] = coeff2;
        b[i] = 6 * (sCur - sPrev);
    }
    // m[n-1] = 0
    A[n - 1][n - 1] = 1;
    b[n - 1] = 0;

    // Gaussian elimination with partial pivoting
    for (let k = 0; k < n; k++) {
        // Partial pivot
        let pivot = k;
        let max = Math.abs(A[k][k]);
        for (let i = k + 1; i < n; i++) {
            const val = Math.abs(A[i][k]);
            if (val > max) {
                max = val;
                pivot = i;
            }
        }
        if (pivot !== k) {
            [A[k], A[pivot]] = [A[pivot], A[k]];
            [b[k], b[pivot]] = [b[pivot], b[k]];
        }
        const pivotVal = A[k][k];
        if (pivotVal === 0) continue; // singular, but shouldn't happen
        for (let i = k + 1; i < n; i++) {
            const factor = A[i][k] / pivotVal;
            for (let j = k; j < n; j++) {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // Back substitution
    const x = Array(n).fill(0);
    for (let i = n - 1; i >= 0; i--) {
        let sum = 0;
        for (let j = i + 1; j < n; j++) {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }

    // Compare with provided result
    if (Array.isArray(result) && result.length === n) {
        let ok = true;
        for (let i = 0; i < n; i++) {
            if (Math.abs(x[i] - result[i]) > 1e-6) {
                ok = false;
                break;
            }
        }
        if (ok) return result;
    }
    return x;
};
