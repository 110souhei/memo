module.exports = input => {
    const { n, queries } = input;
    const edges = new Set();
    const answers = [];
    for (const q of queries) {
        const [a, b] = q.args;
        if (q.kind === 'add') {
            const key = a < b ? `${a}#${b}` : `${b}#${a}`;
            edges.add(key);
        } else if (q.kind === 'del') {
            const key = a < b ? `${a}#${b}` : `${b}#${a}`;
            edges.delete(key);
        } else if (q.kind === 'conn') {
            const adj = Array.from({ length: n }, () => []);
            for (const key of edges) {
                const [u, v] = key.split('#').map(Number);
                adj[u].push(v);
                adj[v].push(u);
            }
            const seen = Array(n).fill(false);
            const queue = [];
            seen[a] = true;
            queue.push(a);
            let found = false;
            while (queue.length) {
                const u = queue.shift();
                if (u === b) {
                    found = true;
                    break;
                }
                for (const v of adj[u]) {
                    if (!seen[v]) {
                        seen[v] = true;
                        queue.push(v);
                    }
                }
            }
            answers.push(found ? 'Yes' : 'No');
        }
    }
    return answers;
};
