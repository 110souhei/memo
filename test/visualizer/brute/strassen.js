module.exports = input => {
    const a = input.a;
    const b = input.b;
    const m = a.length;
    const n = a[0].length;
    const p = b[0].length;
    const res = new Array(m);
    for (let i = 0; i < m; i++) {
        const rowA = a[i];
        const rowRes = new Array(p);
        for (let j = 0; j < p; j++) {
            let sum = 0;
            for (let k = 0; k < n; k++) {
                sum += rowA[k] * b[k][j];
            }
            // eliminate negative zero
            if (sum === 0 && (1 / sum) === -Infinity) sum = 0;
            rowRes[j] = sum;
        }
        res[i] = rowRes;
    }
    return res;
};
