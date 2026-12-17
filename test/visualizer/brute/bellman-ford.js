module.exports = input => {
    const n = input.n;
    const edges = input.edges;
    const INF = Infinity;
    const d = Array.from({ length: n }, () => Array(n).fill(INF));
    for (let i = 0; i < n; i++) d[i][i] = 0;
    for (const { u, v, w } of edges) {
        if (d[u][v] > w) d[u][v] = w;
        if (u === v && d[u][u] > w) d[u][u] = w;
    }
    for (let k = 0; k < n; k++) {
        for (let i = 0; i < n; i++) {
            if (d[i][k] === INF) continue;
            for (let j = 0; j < n; j++) {
                if (d[k][j] === INF) continue;
                const nd = d[i][k] + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    }
    for (let v = 0; v < n; v++) {
        if (d[v][v] < 0 && (v === 0 || d[0][v] !== INF)) {
            return 'negative cycle';
        }
    }
    const result = Array(n);
    for (let v = 0; v < n; v++) {
        result[v] = d[0][v] === INF ? null : d[0][v];
    }
    return result;
};
