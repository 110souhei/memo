module.exports = input => {
    const { n, s, t, edges } = input;
    const m = edges.length;
    const inflow = Array(n).fill(0);
    const outflow = Array(n).fill(0);
    let best = null;
    const dfs = idx => {
        if (idx === m) {
            for (let v = 0; v < n; v++) {
                if (v === s || v === t) continue;
                if (inflow[v] !== outflow[v]) return;
            }
            const value = outflow[s] - inflow[s];
            if (best === null || value > best) best = value;
            return;
        }
        const { u, v, lo, hi } = edges[idx];
        for (let f = lo; f <= hi; f++) {
            inflow[v] += f;
            outflow[u] += f;
            dfs(idx + 1);
            inflow[v] -= f;
            outflow[u] -= f;
        }
    };
    dfs(0);
    return best === null ? 'なし' : best;
};
