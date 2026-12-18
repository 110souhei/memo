module.exports = input => {
    const { a, queries } = input;
    const versions = [a.slice()];
    const result = [];

    for (const q of queries) {
        const args = q.args;
        if (args.length === 3) {
            const [v, i, x] = args;
            const newArr = versions[v].slice();
            newArr[i] = x;
            versions.push(newArr);
        } else if (args.length === 2) {
            const [v, i] = args;
            result.push(versions[v][i]);
        }
    }
    return result;
};
