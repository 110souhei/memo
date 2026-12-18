module.exports = input => {
    const n = input.n;
    const edges = input.edges;
    const m = edges.length;
    let count = 0;
    const bitCount = x => {
        let c = 0;
        while (x) {
            x &= x - 1;
            c++;
        }
        return c;
    };
    for (let mask = 0; mask < (1 << m); mask++) {
        if (bitCount(mask) !== n - 1) continue;
        const parent = Array(n).fill(0).map((_, i) => i);
        const find = x => {
            if (parent[x] !== x) parent[x] = find(parent[x]);
            return parent[x];
        };
        let ok = true;
        for (let i = 0; i < m; i++) {
            if (mask & (1 << i)) {
                const { u, v } = edges[i];
                const pu = find(u);
                const pv = find(v);
                if (pu === pv) {
                    ok = false;
                    break;
                }
                parent[pu] = pv;
            }
        }
        if (!ok) continue;
        const root = find(0);
        for (let i = 1; i < n; i++) {
            if (find(i) !== root) {
                ok = false;
                break;
            }
        }
        if (ok) count++;
    }
    return count;
};
