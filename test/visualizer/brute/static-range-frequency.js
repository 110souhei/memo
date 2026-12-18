module.exports = function (input) {
    const { a, queries } = input;
    const res = [];
    for (let qi = 0; qi < queries.length; qi++) {
        const [l, r, x] = queries[qi];
        let count = 0;
        for (let i = l; i < r; i++) {
            if (a[i] === x) count++;
        }
        res.push(count);
    }
    return res;
};
