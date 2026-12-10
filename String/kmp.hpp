template <typename S>
vector<int> prefix_function(const S& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];
        while (k > 0 && !(s[i] == s[k])) k = pi[k - 1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

// text の中で pattern が現れる開始位置 (昇順)。pattern は空でないこと
template <typename S>
vector<int> find_all(const S& text, const S& pattern) {
    int m = pattern.size();
    auto pi = prefix_function(pattern);
    vector<int> res;
    for (int i = 0, k = 0; i < (int)text.size(); i++) {
        while (k > 0 && (k == m || !(text[i] == pattern[k]))) k = pi[k - 1];
        if (text[i] == pattern[k]) k++;
        if (k == m) res.push_back(i - m + 1);
    }
    return res;
}
