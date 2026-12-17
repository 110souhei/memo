module.exports = input => {
    const n = input.n;
    const adj = Array.from({ length: n }, () => []);
    for (const { u, v } of input.edges) {
        adj[u].push(v);
        adj[v].push(u);
    }
    const res = new Array(n);
    const dist = new Array(n);
    for (let s = 0; s < n; s++) {
        const q = [];
        dist.fill(-1);
        dist[s] = 0;
        q.push(s);
        let head = 0;
        while (head < q.length) {
            const v = q[head++];
            const d = dist[v];
            for (const to of adj[v]) {
                if (dist[to] === -1) {
                    dist[to] = d + 1;
                    q.push(to);
                }
            }
        }
        let sum = 0;
        for (let i = 0; i < n; i++) {
            sum += dist[i];
        }
        res[s] = sum;
    }
    return res;
};
