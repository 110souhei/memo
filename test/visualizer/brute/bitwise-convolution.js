module.exports = ({ op, f, g }) => {
    const n = f.length;
    const h = new Array(n).fill(0);
    for (let i = 0; i < n; i++) {
        for (let j = 0; j < n; j++) {
            let idx;
            if (op === '&' || op === 'and') {
                idx = i & j;
            } else if (op === '|' || op === 'or') {
                idx = i | j;
            } else if (op === '^' || op === 'xor') {
                idx = i ^ j;
            } else {
                throw new Error('Unsupported operation: ' + op);
            }
            h[idx] += f[i] * g[j];
        }
    }
    return h;
};
