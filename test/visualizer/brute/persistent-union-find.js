module.exports = input => {
    const { n, queries } = input;
    const versions = [ [] ];
    const res = [];
    for (const { kind, args } of queries) {
        const [k, u, v] = args;
        const baseEdges = versions[k] || [];
        if (kind === 'unite') {
            const newEdges = baseEdges.slice();
            newEdges.push([u, v]);
            versions.push(newEdges);
        } else if (kind === 'same') {
            const adj = Array.from({ length: n }, () => []);
            for (const [x, y] of baseEdges) {
                adj[x].push(y);
                adj[y].push(x);
            }
            const visited = new Array(n).fill(false);
            const q = [u];
            visited[u] = true;
            let found = false;
            while (q.length) {
                const cur = q.shift();
                if (cur === v) { found = true; break; }
                for (const nb of adj[cur]) {
                    if (!visited[nb]) {
                        visited[nb] = true;
                        q.push(nb);
                    }
                }
            }
            res.push(found);
        }
    }
    return res;
};
