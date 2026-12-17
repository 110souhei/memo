module.exports = input => {
    const s = input;
    const n = s.length;
    const z = new Array(n);
    z[0] = n;
    for (let i = 1; i < n; i++) {
        let j = 0;
        while (i + j < n && s[j] === s[i + j]) {
            j++;
        }
        z[i] = j;
    }
    return z;
};
