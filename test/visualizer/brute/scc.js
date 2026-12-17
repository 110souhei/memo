module.exports = function(input) {
    const n = input.n;
    const edges = input.edges;
    const adj = Array.from({ length: n }, () => []);
    for (const e of edges) {
        adj[e.u].push(e.v);
    }

    const reachable = Array.from({ length: n }, () => Array(n).fill(false));
    for (let i = 0; i < n; i++) reachable[i][i] = true;
    for (const e of edges) reachable[e.u][e.v] = true;

    for (let k = 0; k < n; k++) {
        for (let i = 0; i < n; i++) {
            if (reachable[i][k]) {
                for (let j = 0; j < n; j++) {
                    if (reachable[k][j]) reachable[i][j] = true;
                }
            }
        }
    }

    const visited = Array(n).fill(false);
    const endTime = Array(n).fill(0);
    let tick = 0;
    function dfs(u) {
        visited[u] = true;
        for (const v of adj[u]) {
            if (!visited[v]) dfs(v);
        }
        endTime[u] = tick++;
    }
    for (let i = 0; i < n; i++) {
        if (!visited[i]) dfs(i);
    }

    const compId = Array(n).fill(-1);
    let compCnt = 0;
    for (let i = 0; i < n; i++) {
        if (compId[i] !== -1) continue;
        const cid = compCnt++;
        for (let j = 0; j < n; j++) {
            if (reachable[i][j] && reachable[j][i]) compId[j] = cid;
        }
    }

    const compMax = Array(compCnt).fill(-Infinity);
    for (let v = 0; v < n; v++) {
        const c = compId[v];
        if (endTime[v] > compMax[c]) compMax[c] = endTime[v];
    }

    const compIds = [...Array(compCnt).keys()];
    compIds.sort((a, b) => compMax[b] - compMax[a]);

    const compRank = Array(compCnt);
    compIds.forEach((cid, idx) => { compRank[cid] = idx; });

    const result = Array(n);
    for (let v = 0; v < n; v++) result[v] = compRank[compId[v]];
    return result;
};
