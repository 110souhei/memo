module.exports = input => {
    const substrings = new Set();
    const n = input.length;
    for (let i = 0; i < n; ++i) {
        for (let j = i + 1; j <= n; ++j) {
            substrings.add(input.slice(i, j));
        }
    }
    return substrings.size;
};
