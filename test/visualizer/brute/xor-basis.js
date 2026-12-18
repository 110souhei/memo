module.exports = input => {
    const n = input.length;
    const total = 1 << n;
    const values = new Set();
    let maxVal = 0;
    for (let mask = 0; mask < total; ++mask) {
        let xor = 0;
        for (let i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor ^= input[i];
            }
        }
        values.add(xor);
        if (xor > maxVal) maxVal = xor;
    }
    return {
        rank: Math.log2(values.size),
        max: maxVal
    };
};
