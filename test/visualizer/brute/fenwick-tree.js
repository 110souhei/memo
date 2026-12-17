module.exports = input => {
    const n = input.n;
    const arr = new Array(n + 1).fill(0);
    const answers = [];

    for (const q of input.queries) {
        if (q.kind === 'add') {
            const [i, x] = q.args;
            arr[i] += x;
        } else if (q.kind === 'sum') {
            const [i] = q.args;
            let sum = 0;
            for (let idx = 1; idx <= i; idx++) {
                sum += arr[idx];
            }
            answers.push(sum);
        }
    }
    return answers;
};
