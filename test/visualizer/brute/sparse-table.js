module.exports = input => {
    const { a, queries } = input;
    const result = [];
    for (const { args } of queries) {
        const [l, r] = args;
        let min = a[l];
        for (let i = l + 1; i < r; i++) {
            if (a[i] < min) min = a[i];
        }
        result.push(min);
    }
    return result;
};
