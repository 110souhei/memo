module.exports = input => {
    const set = new Set();
    const res = [];
    for (const q of input.queries) {
        const { kind, args } = q;
        const x = args[0];
        if (kind === 'add') {
            set.add(x);
        } else if (kind === 'del') {
            set.delete(x);
        } else if (kind === 'min') {
            let best = Infinity;
            for (const y of set) {
                const val = x ^ y;
                if (val < best) best = val;
            }
            res.push(best);
        }
    }
    return res;
};
