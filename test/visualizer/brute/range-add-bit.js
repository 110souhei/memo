module.exports = input => {
    const { N, ops } = input;
    const a = new Array(N).fill(0);
    const res = [];
    for (const op of ops) {
        if (op.kind === 'add') {
            for (let i = op.l; i < op.r; i++) a[i] += op.x;
        } else if (op.kind === 'sum') {
            let sum = 0;
            for (let i = op.l; i < op.r; i++) sum += a[i];
            res.push(sum);
        }
    }
    return res;
};
