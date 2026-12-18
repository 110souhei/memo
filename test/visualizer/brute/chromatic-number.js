module.exports = ({ n, edges }) => {
    for (let k = 1; k <= n; k++) {
        const total = Math.pow(k, n);
        for (let mask = 0; mask < total; mask++) {
            let tmp = mask;
            const colors = new Array(n);
            for (let i = 0; i < n; i++) {
                colors[i] = tmp % k;
                tmp = Math.floor(tmp / k);
            }
            let ok = true;
            for (const e of edges) {
                if (colors[e.u] === colors[e.v]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return k;
        }
    }
    return n;
};
