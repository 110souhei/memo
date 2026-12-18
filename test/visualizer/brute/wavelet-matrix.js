module.exports = input => {
    const { a, queries } = input;
    const result = [];
    for (const { args: [l, r, k] } of queries) {
        const slice = a.slice(l, r);
        slice.sort((x, y) => x - y);
        result.push(slice[k]);
    }
    return result;
};
