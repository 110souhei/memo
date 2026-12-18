module.exports = input => {
    const { a, b, p } = input;
    const amod = a % p;
    const bmod = b % p;
    let cur = 1 % p;
    for (let x = 0; x < p; x++) {
        if (cur === bmod) return x;
        cur = (cur * amod) % p;
    }
    return -1;
};
