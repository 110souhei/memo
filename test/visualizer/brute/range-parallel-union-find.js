module.exports = input => {
    const { n, queries } = input;
    const adj = Array.from({ length: n }, () => []);
    for (const q of queries) {
        const [a, b, k] = q;
        for (let i = 0; i < k; i++) {
            const u = a + i;
            const v = b + i;
            if (u < 0 || u >= n || v < 0 || v >= n) continue;
            adj[u].push(v);
            adj[v].push(u);
        }
    }
    const result = new Array(n);
    for (let start = 0; start < n; start++) {
        const visited = new Array(n).fill(false);
        const queue = [start];
        visited[start] = true;
        let min = start;
        let head = 0;
        while (head < queue.length) {
            const v = queue[head++];
            const neighbours = adj[v];
            for (let j = 0; j < neighbours.length; j++) {
                const nb = neighbours[j];
                if (!visited[nb]) {
                    visited[nb] = true;
                    queue.push(nb);
                    if (nb < min) min = nb;
                }
            }
        }
        result[start] = min;
    }
    return result;
};
