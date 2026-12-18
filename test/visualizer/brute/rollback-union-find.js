module.exports = (input) => {
    const { n, queries } = input;
    const stack = [];
    const result = [];
    const N = n + 1; // handle 1-indexed nodes conveniently

    const buildAdjacency = () => {
        const adj = Array.from({ length: N }, () => []);
        for (const [u, v] of stack) {
            adj[u].push(v);
            adj[v].push(u);
        }
        return adj;
    };

    for (const q of queries) {
        const { kind, args } = q;
        if (kind === 'unite') {
            const [u, v] = args;
            stack.push([u, v]);
        } else if (kind === 'undo') {
            stack.pop();
        } else if (kind === 'same') {
            const [u, v] = args;
            const adj = buildAdjacency();
            const visited = new Uint8Array(N);
            const queue = [u];
            visited[u] = 1;
            let found = false;
            for (let head = 0; head < queue.length && !found; head++) {
                const x = queue[head];
                if (x === v) {
                    found = true;
                    break;
                }
                for (const nb of adj[x]) {
                    if (!visited[nb]) {
                        visited[nb] = 1;
                        queue.push(nb);
                    }
                }
            }
            result.push(found);
        }
    }
    return result;
};
