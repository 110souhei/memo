module.exports = input => {
    const n = input.n;
    const group = new Array(n);
    for (let i = 0; i < n; i++) group[i] = i;

    const answers = [];
    let groups = n;

    for (const q of input.queries) {
        const [u, v] = q.args;
        const g1 = group[u];
        const g2 = group[v];

        if (q.kind === 'same') {
            answers.push(g1 === g2);
        } else if (q.kind === 'unite') {
            if (g1 !== g2) {
                for (let i = 0; i < n; i++) {
                    if (group[i] === g1) group[i] = g2;
                }
                groups--;
            }
        }
    }

    return { answers, groups };
};
