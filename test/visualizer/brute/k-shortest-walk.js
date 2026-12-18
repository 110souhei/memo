module.exports = ({ n, s, t, k, edges }) => {
    // cnt[L][v]: 長さがちょうど L の、s から v への歩道の個数
    const cnt = [], result = [];
    for (let L = 0; L <= 700 && result.length < k; L++) {
        cnt.push(Array(n).fill(0));
        if (L === 0) cnt[0][s] = 1;
        for (const { u, v, w } of edges) if (L >= w) cnt[L][v] = Math.min(1000, cnt[L][v] + cnt[L - w][u]);
        for (let c = cnt[L][t]; c > 0 && result.length < k; c--) result.push(L);
    }
    return result;
};
