module.exports = input => {
    const { n, edges } = input;
    const INF = 1e15;
    const dist = Array.from({ length: n }, () => Array(n).fill(INF));
    for (let i = 0; i < n; i++) dist[i][i] = 0;
    for (const { u, v, w } of edges) {
        const i = u;
        const j = v;
        dist[i][j] = w;
        dist[j][i] = w;
    }
    for (let k = 0; k < n; k++) {
        const dk = dist[k];
        for (let i = 0; i < n; i++) {
            const di = dist[i];
            const aik = di[k];
            if (aik === INF) continue;
            for (let j = 0; j < n; j++) {
                const newDist = aik + dk[j];
                if (newDist < di[j]) di[j] = newDist;
            }
        }
    }
    let maxDist = 0;
    for (let i = 0; i < n; i++) {
        for (let j = i + 1; j < n; j++) {
            if (dist[i][j] > maxDist) maxDist = dist[i][j];
        }
    }
    return maxDist;
};
