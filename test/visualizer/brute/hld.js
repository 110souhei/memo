module.exports = input => {
    const parent = input.parent;
    const n = parent.length;
    const queries = input.queries;
    const res = new Array(queries.length);
    for (let i = 0; i < queries.length; i++) {
        const q = queries[i];
        if (q.kind !== 'path') {
            res[i] = NaN;
            continue;
        }
        let [u, v] = q.args;
        if (typeof u !== 'number' || typeof v !== 'number' || u < 0 || u >= n || v < 0 || v >= n) {
            res[i] = NaN;
            continue;
        }
        const upDist = new Map();
        let distU = 0;
        let x = u;
        while (x !== -1) {
            upDist.set(x, distU);
            x = parent[x];
            distU++;
        }
        let distV = 0;
        let y = v;
        let found = false;
        while (y !== -1) {
            if (upDist.has(y)) {
                const du = upDist.get(y);
                res[i] = du + distV + 1;
                found = true;
                break;
            }
            y = parent[y];
            distV++;
        }
        if (!found) res[i] = NaN;
    }
    return res;
};
