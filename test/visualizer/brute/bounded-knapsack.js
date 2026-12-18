module.exports = input => {
    const { W, items } = input;
    let best = 0;
    const dfs = (idx, weight, value) => {
        if (idx === items.length) {
            if (value > best) best = value;
            return;
        }
        const { w, v, k } = items[idx];
        for (let cnt = 0; cnt <= k; cnt++) {
            const newWeight = weight + cnt * w;
            if (newWeight > W) break;
            dfs(idx + 1, newWeight, value + cnt * v);
        }
    };
    dfs(0, 0, 0);
    return best;
};
