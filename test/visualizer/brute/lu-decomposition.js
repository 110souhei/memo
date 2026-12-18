module.exports = (input, result) => {
    const a = input.a;
    const b = input.b;
    const det = (mat) => {
        const n = mat.length;
        if (n === 1) return mat[0][0];
        let sum = 0;
        for (let j = 0; j < n; j++) {
            const minor = [];
            for (let i = 1; i < n; i++) {
                const row = [];
                for (let k = 0; k < n; k++) {
                    if (k !== j) row.push(mat[i][k]);
                }
                minor.push(row);
            }
            const sign = j % 2 === 0 ? 1 : -1;
            sum += sign * mat[0][j] * det(minor);
        }
        return sum;
    };
    const detA = det(a);
    const quotients = [];
    const n = a.length;
    for (let j = 0; j < n; j++) {
        const newMat = [];
        for (let i = 0; i < n; i++) {
            const row = a[i].slice();
            row[j] = b[i];
            newMat.push(row);
        }
        const detAj = det(newMat);
        quotients[j] = detAj / detA;
    }
    for (let j = 0; j < n; j++) {
        if (Math.abs(result[j] - quotients[j]) > 1e-6) {
            return quotients;
        }
    }
    return result;
};
