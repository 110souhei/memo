module.exports = ({ parent, queries }) => {
    const res = [];
    for (const q of queries) {
        let v = q.args[0];
        let k = q.args[1];
        while (k > 0 && v !== -1) {
            v = parent[v];
            k--;
        }
        res.push(v);
    }
    return res;
};
