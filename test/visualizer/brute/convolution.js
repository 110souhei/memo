module.exports = input => {
    const { a, b } = input;
    const aLen = a.length;
    const bLen = b.length;
    const cLen = aLen + bLen - 1;
    const c = new Array(cLen).fill(0);
    for (let i = 0; i < aLen; i++) {
        const ai = a[i];
        for (let j = 0; j < bLen; j++) {
            c[i + j] += ai * b[j];
        }
    }
    return c;
};
