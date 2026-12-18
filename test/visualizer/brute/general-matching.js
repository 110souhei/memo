module.exports = (input, result) => {
    const n = input.n;
    const edges = input.edges || [];
    const neigh = Array.from({ length: n }, () => []);
    const edgeSet = new Set();
    for (const { u, v } of edges) {
        neigh[u].push(v);
        neigh[v].push(u);
        const key = u < v ? `${u}|${v}` : `${v}|${u}`;
        edgeSet.add(key);
    }
    const fullMask = (1 << n) - 1;
    const memo = new Int16Array(1 << n).fill(-1);
    function solve(mask) {
        if (mask === fullMask) return 0;
        const m = memo[mask];
        if (m !== -1) return m;
        let i = 0;
        while (mask & (1 << i)) i++;
        let best = solve(mask | (1 << i));
        for (const j of neigh[i]) {
            if (!(mask & (1 << j))) {
                const val = 1 + solve(mask | (1 << i) | (1 << j));
                if (val > best) best = val;
            }
        }
        memo[mask] = best;
        return best;
    }
    const best = solve(0);
    const match = Array(n).fill(-1);
    function build(mask) {
        if (mask === fullMask) return;
        let i = 0;
        while (mask & (1 << i)) i++;
        const curBest = solve(mask);
        // skip i
        if (solve(mask | (1 << i)) === curBest) {
            build(mask | (1 << i));
            return;
        }
        for (const j of neigh[i]) {
            if (!(mask & (1 << j))) {
                if (solve(mask | (1 << i) | (1 << j)) + 1 === curBest) {
                    match[i] = j;
                    match[j] = i;
                    build(mask | (1 << i) | (1 << j));
                    return;
                }
            }
        }
    }
    build(0);
    if (!result || typeof result !== 'object') return 'result is not an object';
    if (typeof result.size !== 'number') return 'result.size is not a number';
    if (result.size !== best) return `result.size (${result.size}) does not equal best (${best})`;
    if (!Array.isArray(result.match)) return 'result.match is not an array';
    if (result.match.length !== n) return `result.match length (${result.match.length}) does not equal n (${n})`;
    const used = new Int16Array(n);
    for (let v = 0; v < n; v++) {
        const m = result.match[v];
        if (m === -1) continue;
        if (!(m >= 0 && m < n)) return `match[${v}] (${m}) out of bounds`;
        used[v] = 1;
    }
    let matchedCount = 0;
    for (let v = 0; v < n; v++) {
        const m = result.match[v];
        if (m === -1) continue;
        if (result.match[m] !== v) return `match inconsistency: match[${v}]=${m} but match[${m}]=${result.match[m]}`;
        const key = v < m ? `${v}|${m}` : `${m}|${v}`;
        if (!edgeSet.has(key)) return `no edge between ${v} and ${m}`;
        if (v < m) matchedCount += 2;
    }
    if (matchedCount !== 2 * result.size) return `matched vertices count (${matchedCount}) not equal to 2*size (${2 * result.size})`;
    return result;
};
