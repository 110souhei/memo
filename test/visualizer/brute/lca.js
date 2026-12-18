module.exports = input => {
    const { parent, queries } = input;
    return queries.map(q => {
        const [u, v] = q.args;
        const seen = new Set();
        for (let x = u; x !== -1; x = parent[x]) seen.add(x);
        for (let y = v; y !== -1; y = parent[y]) if (seen.has(y)) return y;
        return -1;
    });
};
