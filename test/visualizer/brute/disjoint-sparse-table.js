module.exports = ({ a, queries }) => {
    const result = [];
    for (const q of queries) {
        const [l, r] = q.args;
        let sum = 0;
        for (let i = l; i <= r; i++) {
            sum += a[i];
        }
        result.push(sum);
    }
    return result;
};
