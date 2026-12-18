module.exports = input => {
    const a = input;
    const n = a.length;
    const dist = Array(n).fill(-1);
    const len = Array(n).fill(-1);

    for (let start = 0; start < n; ++start) {
        if (dist[start] !== -1) continue;

        const path = [];
        const pos = Object.create(null);
        let cur = start;

        while (true) {
            if (cur in pos) {
                // Found cycle
                const cycleStartIdx = pos[cur];
                const cycleLen = path.length - cycleStartIdx;

                for (let i = cycleStartIdx; i < path.length; ++i) {
                    const node = path[i];
                    len[node] = cycleLen;
                    dist[node] = 0;
                }
                for (let i = cycleStartIdx - 1; i >= 0; --i) {
                    const node = path[i];
                    dist[node] = cycleStartIdx - i;
                    len[node] = cycleLen;
                }
                break;
            }

            if (dist[cur] !== -1) {
                // Reached a node with known distances
                const baseDist = dist[cur];
                const baseLen = len[cur];
                for (let i = path.length - 1; i >= 0; --i) {
                    const node = path[i];
                    dist[node] = baseDist + (path.length - i);
                    len[node] = baseLen;
                }
                break;
            }

            // Continue following the graph
            pos[cur] = path.length;
            path.push(cur);
            cur = a[cur];

            if (path.length > n + 5) {
                throw new Error('Infinite loop detected');
            }
        }
    }

    return { dist, len };
};
