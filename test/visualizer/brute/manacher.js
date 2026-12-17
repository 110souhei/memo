module.exports = input => {
    const s = input;
    const n = s.length;
    for (let len = n; len >= 1; len--) {
        for (let i = 0; i + len <= n; i++) {
            let l = i, r = i + len - 1;
            let ok = true;
            while (l < r) {
                if (s[l] !== s[r]) { ok = false; break; }
                l++; r--;
            }
            if (ok) return s.slice(i, i + len);
        }
    }
    return "";
};
