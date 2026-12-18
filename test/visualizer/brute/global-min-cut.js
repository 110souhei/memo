module.exports = input => {
    const { n, edges } = input;
    const totalMask = (1 << n) - 1;
    let best = Infinity;
    for (let mask = 1; mask < totalMask; mask++) {
        let sum = 0;
        for (const e of edges) {
            const uBit = (mask >> e.u) & 1;
            const vBit = (mask >> e.v) & 1;
            if (uBit !== vBit) sum += e.w;
        }
        if (sum < best) best = sum;
    }
    return best;
};
