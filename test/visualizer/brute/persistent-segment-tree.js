module.exports = ({ a, queries }) => {
    const versions = [a.slice()];
    const answers = [];
    for (const q of queries) {
        const type = q.kind;
        if (type === 'set') {
            const [v, i, x] = q.args;
            const src = versions[v];
            const nd = src.slice();
            nd[i] = x;
            versions.push(nd);
        } else if (type === 'sum') {
            const [v, l, r] = q.args;
            const arr = versions[v];
            let sum = 0;
            for (let idx = l; idx < r; idx++) {
                sum += arr[idx];
            }
            answers.push(sum);
        }
    }
    return answers;
};
