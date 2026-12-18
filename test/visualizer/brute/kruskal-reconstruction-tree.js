module.exports = input => {
    const { n, edges } = input;
    const dist = Array.from({ length: n }, () => Array(n).fill(Infinity));
    for (let i = 0; i < n; i++) dist[i][i] = 0;
    for (const { u, v, w } of edges) {
        if (dist[u][v] > w) {
            dist[u][v] = w;
            dist[v][u] = w;
        }
    }
    for (let k = 0; k < n; k++) {
        for (let i = 0; i < n; i++) {
            if (dist[i][k] === Infinity) continue;
            for (let j = 0; j < n; j++) {
                if (dist[k][j] === Infinity) continue;
                const newVal = Math.max(dist[i][k], dist[k][j]);
                if (newVal < dist[i][j]) dist[i][j] = newVal;
            }
        }
    }
    return dist.map(row => row.map(val => (val === Infinity ? null : val)));
};
