module.exports = input => {
    const { L, R, edges } = input;
    const adj = Array.from({ length: L }, () => 0);
    edges.forEach(({ a, b }) => {
        adj[a] |= 1 << b;
    });

    const memo = new Map();
    const dfs = (i, mask) => {
        if (i === L) return 0;
        const key = i + '|' + mask;
        if (memo.has(key)) return memo.get(key);

        let best = dfs(i + 1, mask); // skip current left vertex
        const neigh = adj[i];
        for (let r = 0; r < R; r++) {
            if ((neigh >> r) & 1 && !(mask >> r & 1)) {
                best = Math.max(best, 1 + dfs(i + 1, mask | (1 << r)));
            }
        }

        memo.set(key, best);
        return best;
    };

    return dfs(0, 0);
};
