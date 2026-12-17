module.exports = input => {
    const { h, w, a, queries } = input;
    const res = [];
    for (const q of queries) {
        const [x1, y1, x2, y2] = q.args;
        let sum = 0;
        for (let i = x1; i < x2; i++) {
            for (let j = y1; j < y2; j++) {
                sum += a[i][j];
            }
        }
        res.push(sum);
    }
    return res;
};
