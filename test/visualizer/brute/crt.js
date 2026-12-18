module.exports = input => {
    const gcd = (a, b) => {
        while (b !== 0) {
            const t = b;
            b = a % b;
            a = t;
        }
        return a;
    };
    const lcm = (a, b) => (a / gcd(a, b)) * b;
    if (!input || input.length === 0) return null;
    let L = 1;
    for (const [_, m] of input) {
        L = lcm(L, m);
    }
    for (let x = 0; x < L; ++x) {
        let ok = true;
        for (const [r, m] of input) {
            if (x % m !== r) {
                ok = false;
                break;
            }
        }
        if (ok) return [x, L];
    }
    return null;
};
