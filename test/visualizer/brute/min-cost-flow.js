module.exports = input => {
    const { n, F, edges } = input;
    const m = edges.length;
    const flowArr = new Array(m);
    const inc = new Array(n).fill(0);
    const outc = new Array(n).fill(0);

    let bestFlow = -1;
    let bestCost = Infinity;

    function dfs(idx) {
        if (idx === m) {
            // Check conservation for all vertices except source(0) and sink(n-1)
            for (let v = 1; v < n - 1; v++) {
                if (inc[v] - outc[v] !== 0) return;
            }
            const netOut = outc[0] - inc[0]; // flow leaving source
            if (netOut < 0 || netOut > F) return;
            const costSum = flowArr.reduce((sum, f, i) => sum + f * edges[i].cost, 0);
            if (netOut > bestFlow || (netOut === bestFlow && costSum < bestCost)) {
                bestFlow = netOut;
                bestCost = costSum;
            }
            return;
        }

        const { u, v, cap } = edges[idx];
        for (let f = 0; f <= cap; f++) {
            flowArr[idx] = f;
            inc[v] += f;   // flow enters v
            outc[u] += f;  // flow leaves u
            dfs(idx + 1);
            inc[v] -= f;
            outc[u] -= f;
        }
    }

    dfs(0);
    return { flow: bestFlow, cost: bestCost };
};
