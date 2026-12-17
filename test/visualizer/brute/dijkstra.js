module.exports = input => {
    const { n, edges } = input;
    const dist = new Array(n).fill(Infinity);
    dist[0] = 0;
    for (let i = 0; i < n - 1; i++) {
        let updated = false;
        for (const { u, v, w } of edges) {
            const du = dist[u];
            if (du !== Infinity) {
                const dv = du + w;
                if (dv < dist[v]) {
                    dist[v] = dv;
                    updated = true;
                }
            }
        }
        if (!updated) break;
    }
    return dist.map(d => (d === Infinity ? null : d));
};
