module.exports = input => {
    const { h, w, queries } = input;
    const table = Array.from({ length: h + 1 }, () => Array(w + 1).fill(0));
    const answers = [];
    for (const q of queries) {
        if (q.kind === 'add') {
            const [x, y, delta] = q.args;
            const ix = x;
            const iy = y;
            table[ix][iy] += delta;
        } else if (q.kind === 'sum') {
            const [x1, y1, x2, y2] = q.args;
            let sum = 0;
            for (let x = x1; x <= x2; x++) {
                for (let y = y1; y <= y2; y++) {
                    sum += table[x][y];
                }
            }
            answers.push(sum);
        }
    }
    return answers;
};
