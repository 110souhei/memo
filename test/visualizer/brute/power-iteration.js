module.exports = (input, result) => {
    const [a, b, c] = input;
    const m = (a + c) / 2;
    const diff = (a - c) / 2;
    const val = Math.sqrt(diff * diff + b * b);
    const lam1 = m + val;
    const lam2 = m - val;
    const theLargest = Math.abs(lam1) >= Math.abs(lam2) ? lam1 : lam2;
    if (Math.abs(result - theLargest) <= 1e-6) {
        return result;
    } else {
        return theLargest;
    }
};
