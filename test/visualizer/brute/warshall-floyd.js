module.exports = input => {
    const { n, edges } = input;
    const result = Array.from({ length: n }, () => Array(n).fill(null));
    for (let s = 0; s < n; ++s) {
        const dist = new Array(n).fill(Infinity);
        dist[s] = 0;
        for (let i = 0; i < n; ++i) {
            for (const { u, v, w } of edges) {
                if (dist[u] !== Infinity && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }
        for (let v = 0; v < n; ++v) {
            if (v === s) {
                result[s][v] = 0;
            } else if (dist[v] !== Infinity) {
                result[s][v] = dist[v];
            }
        }
    }
    return result;
};
