module.exports = ({ n, edges }) => {
    const INF = 1e18;
    const dist = new Array(n).fill(INF);
    dist[0] = 0;
    for (let i = 0; i < n; i++) {
        let updated = false;
        for (const e of edges) {
            const { u, v, w } = e;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated) break;
    }
    return dist.map(d => (d === INF ? null : d));
};
