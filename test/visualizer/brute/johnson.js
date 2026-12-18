module.exports = input => {
    const { n, edges } = input;
    const INF = Infinity;
    const dist = Array.from({ length: n }, () => Array(n).fill(INF));
    for (let i = 0; i < n; i++) {
        dist[i][i] = 0;
    }
    for (const { u, v, w } of edges) {
        if (dist[u][v] > w) {
            dist[u][v] = w;
        }
    }
    for (let k = 0; k < n; k++) {
        for (let i = 0; i < n; i++) {
            if (dist[i][k] === INF) continue;
            for (let j = 0; j < n; j++) {
                if (dist[k][j] === INF) continue;
                const nd = dist[i][k] + dist[k][j];
                if (nd < dist[i][j]) {
                    dist[i][j] = nd;
                }
            }
        }
    }
    for (let i = 0; i < n; i++) {
        if (dist[i][i] < 0) return 'negative cycle';
    }
    const result = dist.map(row => row.map(val => (val === INF ? null : val)));
    return result;
};
