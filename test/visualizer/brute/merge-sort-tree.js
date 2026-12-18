module.exports = ({ a, queries }) => {
    const result = [];
    for (let q of queries) {
        let l, r, x;
        if (Array.isArray(q)) {
            [l, r, x] = q;
        } else if (q && typeof q === 'object') {
            l = q.args[0];
            r = q.args[1];
            x = q.args[2];
        } else {
            continue;
        }
        const start = Math.max(0, l);
        const end = Math.min(a.length, r);
        let cnt = 0;
        for (let i = start; i < end; i++) {
            if (a[i] < x) cnt++;
        }
        result.push(cnt);
    }
    return result;
};
