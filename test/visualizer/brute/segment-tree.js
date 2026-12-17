module.exports = input => {
    const a = input.a.slice();
    const res = [];
    for (const q of input.queries) {
        if (q.kind === 'set') {
            const [p, x] = q.args;
            a[p] = x;
        } else if (q.kind === 'min') {
            const [l, r] = q.args;
            let min = Infinity;
            for (let i = l; i < r; i++) {
                if (a[i] < min) min = a[i];
            }
            res.push(min);
        }
    }
    return res;
};
