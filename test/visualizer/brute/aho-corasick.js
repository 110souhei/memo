module.exports = input => {
    const { text, words } = input;
    const uniqueWords = Array.from(new Set(words));
    uniqueWords.sort((a, b) => b.length - a.length);
    const result = [];
    const n = text.length;
    for (let e = 0; e < n; e++) {
        for (const w of uniqueWords) {
            const start = e + 1 - w.length;
            if (start < 0) continue;
            if (text.slice(start, e + 1) === w) {
                result.push([start, w]);
            }
        }
    }
    return result;
};
