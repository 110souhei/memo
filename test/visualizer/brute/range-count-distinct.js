module.exports = ({ a, queries }) => {
    const res = [];
    for (let i = 0; i < queries.length; i++) {
        const { args } = queries[i];
        const [l, r] = args;
        const seen = new Set();
        for (let j = l; j < r; j++) {
            seen.add(a[j]);
        }
        res.push(seen.size);
    }
    return res;
};
