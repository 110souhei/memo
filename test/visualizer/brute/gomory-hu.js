module.exports = input => {
    const { n, edges } = input;
    const result = Array.from({ length: n }, () => new Array(n).fill(0));
    const lim = 1 << n;
    for (let i = 0; i < n; i++) {
        for (let j = i + 1; j < n; j++) {
            let min = Infinity;
            for (let mask = 0; mask < lim; mask++) {
                if (!((mask >> i) & 1)) continue;
                if ((mask >> j) & 1) continue;
                let total = 0;
                for (const e of edges) {
                    const uOn = (mask >> e.u) & 1;
                    const vOn = (mask >> e.v) & 1;
                    if (uOn !== vOn) total += e.w;
                }
                if (total < min) min = total;
                if (min === 0) break;
            }
            result[i][j] = result[j][i] = min;
        }
    }
    return result;
};
