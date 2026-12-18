module.exports = ({ n, edges }) => {
    const g = Array.from({ length: n }, () => Array(n).fill(false));
    for (const { u, v } of edges) g[u][v] = g[v][u] = true;
    let count = 0;
    for (let i = 0; i < n; i++)
        for (let j = i + 1; j < n; j++)
            for (let k = j + 1; k < n; k++)
                if (g[i][j] && g[i][k] && g[j][k]) count++;
    return count;
};
