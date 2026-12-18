module.exports = input => {
    const { parent, queries } = input;
    const n = parent.length;
    const result = [];
    for (const q of queries) {
        if (q.kind !== 'sub' || !Array.isArray(q.args) || q.args.length !== 1) {
            result.push(0);
            continue;
        }
        const v = q.args[0];
        if (v < 0 || v >= n) {
            result.push(0);
            continue;
        }
        let cnt = 0;
        for (let u = 0; u < n; ++u) {
            let cur = u;
            const visited = new Set();
            while (cur !== -1) {
                if (cur === v) {
                    ++cnt;
                    break;
                }
                if (visited.has(cur)) {
                    // cycle detected; stop traversal for this u
                    break;
                }
                visited.add(cur);
                cur = parent[cur];
            }
        }
        result.push(cnt);
    }
    return result;
};
