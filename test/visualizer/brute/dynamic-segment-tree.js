module.exports = input => {
    const a = new Array(16).fill(0);
    const res = [];
    for (const q of input.queries) {
        if (q.kind === 'set') {
            const [p, x] = q.args;
            a[p] = x;
        } else if (q.kind === 'prod') {
            const [l, r] = q.args;
            let sum = 0;
            for (let i = l; i < r; ++i) sum += a[i];
            res.push(sum);
        }
    }
    return res;
};
