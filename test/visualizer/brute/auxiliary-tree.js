module.exports = input => {
    const { parent, chosen } = input;
    const n = parent.length;
    const ancestors = Array.from({ length: n }, (_, i) => {
        const res = [];
        let cur = i;
        while (cur !== -1) {
            res.push(cur);
            cur = parent[cur];
        }
        return res;
    });
    const depth = ancestors.map(a => a.length - 1); // depth root has depth 0
    const kept = new Set();
    chosen.forEach(v => kept.add(v));
    for (let i = 0; i < chosen.length; i++) {
        for (let j = i + 1; j < chosen.length; j++) {
            const a = chosen[i], b = chosen[j];
            const setA = new Set(ancestors[a]);
            const lca = ancestors[b].find(v2 => setA.has(v2));
            if (lca !== undefined) kept.add(lca);
        }
    }
    const keptArray = Array.from(kept);
    const root = keptArray.reduce((best, v) => depth[v] < depth[best] ? v : best, keptArray[0]);
    const parentMap = new Map();
    keptArray.forEach(v => {
        if (v === root) return;
        const set = new Set(ancestors[v]);
        for (let anc of ancestors[v]) {
            if (anc === v) continue;
            if (kept.has(anc)) {
                parentMap.set(v, anc);
                break;
            }
        }
    });
    const result = [];
    parentMap.forEach((p, v) => {
        result.push([p, v]);
    });
    result.sort((a, b) => a[1] - b[1]);
    return result;
};
