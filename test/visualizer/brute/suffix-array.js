module.exports = s => {
    const n = s.length;
    const arr = Array.from({ length: n }, (_, i) => i);
    arr.sort((a, b) => {
        let i = a;
        let j = b;
        while (i < n && j < n) {
            const ca = s.charCodeAt(i);
            const cb = s.charCodeAt(j);
            if (ca !== cb) return ca - cb;
            i++;
            j++;
        }
        if (i === n && j === n) return 0;
        if (i === n) return -1;
        return 1;
    });
    return arr;
};
