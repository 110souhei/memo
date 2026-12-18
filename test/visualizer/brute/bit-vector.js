module.exports = ({ s, queries }) => {
    const onesPos = [];
    for (let i = 0; i < s.length; i++) {
        if (s[i] === '1') {
            onesPos.push(i);
        }
    }
    const result = queries.map(q => {
        if (q.kind === 'rank') {
            const x = q.x;
            let cnt = 0;
            for (let i = 0; i < x && i < s.length; i++) {
                if (s[i] === '1') cnt++;
            }
            return cnt;
        } else if (q.kind === 'select') {
            const x = q.x;
            return x < 0 || x >= onesPos.length ? -1 : onesPos[x];
        } else {
            throw new Error(`Unknown query kind: ${q.kind}`);
        }
    });
    return result;
};
