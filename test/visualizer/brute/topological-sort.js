module.exports = input => {
    const n = input.n;
    const edges = input.edges;
    const indegree = Array(n).fill(0);
    for (const e of edges) indegree[e.v]++;
    const ready = [];
    for (let i = 0; i < n; i++) if (indegree[i] === 0) ready.push(i);
    const taken = Array(n).fill(false);
    const result = [];
    let idx = 0;
    const inReady = val => {
        for (let i = 0; i < ready.length; i++) if (ready[i] === val) return true;
        return false;
    };
    while (idx < ready.length) {
        const v = ready[idx++];
        if (taken[v]) continue;
        taken[v] = true;
        result.push(v);
        for (let i = 0; i < edges.length; i++) {
            const e = edges[i];
            if (e.u !== v) continue;
            const u = e.v;
            let can = true;
            for (let j = 0; j < edges.length; j++) {
                const e2 = edges[j];
                if (e2.v !== u) continue;
                if (e2.u === v && j > i) continue;
                if (!taken[e2.u]) { can = false; break; }
            }
            if (can && !taken[u] && !inReady(u)) ready.push(u);
        }
    }
    return result.length === n ? result : null;
};
