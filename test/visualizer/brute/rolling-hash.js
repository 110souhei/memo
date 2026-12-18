module.exports = ({ s, t }) => {
    const result = [];
    if (t.length === 0 || s.length < t.length) return result;
    for (let i = 0; i <= s.length - t.length; i++) {
        let matched = true;
        for (let j = 0; j < t.length; j++) {
            if (s[i + j] !== t[j]) {
                matched = false;
                break;
            }
        }
        if (matched) result.push(i);
    }
    return result;
};
