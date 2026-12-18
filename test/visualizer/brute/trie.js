module.exports = input => {
    let sum = 0;
    const n = input.length;
    for (let i = 0; i < n - 1; i++) {
        const s1 = input[i];
        for (let j = i + 1; j < n; j++) {
            const s2 = input[j];
            let k = 0;
            const len1 = s1.length;
            const len2 = s2.length;
            while (k < len1 && k < len2 && s1[k] === s2[k]) {
                k++;
            }
            sum += k;
        }
    }
    return sum;
};
