module.exports = input => {
    const result = [];
    const lines = [];
    for (const op of input.queries || input) {
        if (op.kind === 'add') {
            const [a, b] = op.args;
            lines.push([a, b]);
        } else if (op.kind === 'min') {
            const [x] = op.args;
            if (lines.length === 0) {
                result.push(null);
            } else {
                let best = Infinity;
                for (const [a, b] of lines) {
                    const val = a * x + b;
                    if (val < best) best = val;
                }
                result.push(best);
            }
        }
    }
    return result;
};
