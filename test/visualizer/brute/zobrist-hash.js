module.exports = input => {
    const { a, b, queries } = input;
    const res = [];
    for (let i = 0; i < queries.length; i++) {
        const [x, y] = queries[i];
        const setA = new Set(a.slice(0, x));
        const setB = new Set(b.slice(0, y));
        if (setA.size !== setB.size) {
            res.push(false);
            continue;
        }
        const arrA = Array.from(setA).sort((u, v) => u - v);
        const arrB = Array.from(setB).sort((u, v) => u - v);
        let equal = true;
        for (let j = 0; j < arrA.length; j++) {
            if (arrA[j] !== arrB[j]) {
                equal = false;
                break;
            }
        }
        res.push(equal);
    }
    return res;
};
