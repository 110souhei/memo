module.exports = input => {
    const n = input.length;
    const result = Array(n).fill(-1);
    const build = (l, r, parent) => {
        if (l >= r) return;
        let minIdx = l;
        for (let i = l + 1; i < r; ++i) {
            if (input[i] < input[minIdx]) minIdx = i;
        }
        result[minIdx] = parent;
        build(l, minIdx, minIdx);
        build(minIdx + 1, r, minIdx);
    };
    build(0, n, -1);
    return result;
};
