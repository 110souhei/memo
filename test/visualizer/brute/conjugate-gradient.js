module.exports = (input, result) => {
    const a  = input.A[0][0];
    const b  = input.A[0][1];
    const c  = input.A[1][1];
    const p  = input.b[0];
    const q  = input.b[1];

    const det = a * c - b * b;
    // If det == 0 we cannot solve, but we still handle it
    if (det === 0) {
        return 'Unsolvable: determinant is zero';
    }

    const sol = [
        (p * c - b * q) / det,
        (a * q - b * p) / det
    ];

    // Compare the provided result with the computed solution
    const eps = 1e-6;
    const ok = (
        Math.abs(result[0] - sol[0]) <= eps &&
        Math.abs(result[1] - sol[1]) <= eps
    );

    if (ok) {
        return result;
    }

    return `Incorrect result: expected [${sol[0].toFixed(12)}, ${sol[1].toFixed(12)}], got [${result[0]}, ${result[1]}]`;
};
