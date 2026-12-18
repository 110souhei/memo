module.exports = ({ A, K }) => {
    const Abig = BigInt(A);
    const Kbig = BigInt(K);
    if (Kbig <= 0n) return 0;
    let x = 0n;
    let ans = 0n;
    while (true) {
        const pow = x ** Kbig;
        if (pow > Abig) break;
        ans = x;
        x += 1n;
    }
    return Number(ans);
};
