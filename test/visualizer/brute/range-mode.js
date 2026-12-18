module.exports = (input, result) => {
    const { a, queries } = input;
    if (!Array.isArray(result) || result.length !== queries.length) {
        return 'Wrong length';
    }
    for (let i = 0; i < queries.length; i++) {
        const [l, r] = queries[i];
        const freq = Object.create(null);
        for (let j = l; j < r; j++) {
            const val = a[j];
            freq[val] = (freq[val] || 0) + 1;
        }
        let maxCnt = 0;
        let valWithMax = null;
        for (const key in freq) {
            const c = freq[key];
            if (c > maxCnt) {
                maxCnt = c;
                valWithMax = Number(key);
            }
        }
        const [mode, count] = result[i];
        if (count !== maxCnt) {
            return `Expected ${valWithMax} with count ${maxCnt}`;
        }
        if (freq[mode] !== maxCnt) {
            return `Expected ${valWithMax} with count ${maxCnt}`;
        }
    }
    return result;
};
