module.exports = input => {
    const { n, queries: terms } = input;
    let best = Infinity;
    const limit = 1 << n;
    for (let mask = 0; mask < limit; mask++) {
        let sum = 0;
        for (let i = 0; i < terms.length; i++) {
            const t = terms[i];
            const kind = t.kind;
            const args = t.args;
            if (kind === 'zero') {
                const idx = args[0];
                const val = args[1];
                if (((mask >> idx) & 1) === 0) sum += val;
            } else if (kind === 'one') {
                const idx = args[0];
                const val = args[1];
                if (((mask >> idx) & 1) === 1) sum += val;
            } else if (kind === 'pair') {
                const u = args[0];
                const v = args[1];
                const val = args[2];
                if (((mask >> u) & 1) === 0 && ((mask >> v) & 1) === 1) sum += val;
            }
        }
        if (sum < best) best = sum;
    }
    return best;
};
