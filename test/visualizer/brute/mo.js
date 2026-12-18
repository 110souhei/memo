module.exports = input => {
    const { a, queries } = input;
    const result = [];
    for (let i = 0; i < queries.length; i++) {
        const q = queries[i];
        if (q.kind !== 'count') {
            throw new Error('Unsupported query kind');
        }
        const [l, r] = q.args;
        if (l < 0 || r > a.length || l > r) {
            throw new Error('Invalid query bounds');
        }
        const set = new Set();
        for (let j = l; j < r; j++) {
            set.add(a[j]);
        }
        result.push(set.size);
    }
    return result;
};
