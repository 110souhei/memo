// Lyndon 分解の区切り {0, ..., |s|}。隣り合う区切りの間が 1 つの因子 (Duval の方法)
template <typename S>
vector<int> lyndon_factorization(const S& s) {
    int n = s.size();
    vector<int> res = {0};
    for (int i = 0; i < n;) {
        // s[i:j] は、長さ j - k の Lyndon 語の繰り返しに、その接頭辞をつけたもの
        int j = i + 1, k = i;
        while (j < n && !(s[j] < s[k])) {
            k = s[k] < s[j] ? i : k + 1;
            j++;
        }
        while (i <= k) i += j - k, res.push_back(i);
    }
    return res;
}

// s[i:] + s[:i] が辞書順最小になる i (複数あれば最小のもの)
template <typename S>
int min_cyclic_shift(const S& s) {
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        int a = i + k < n ? i + k : i + k - n, b = j + k < n ? j + k : j + k - n;
        if (s[a] == s[b]) {
            k++;
            continue;
        }
        // 負けた側の k + 1 個の開始位置は、どれも最小にならない
        if (s[b] < s[a]) i += k + 1;
        else j += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}

// res[i]: s[:i+1] の空でない接尾辞のうち、辞書順最小のものの開始位置
template <typename S>
vector<int> min_suffix_of_prefixes(const S& s) {
    int n = s.size();
    vector<int> res(n);
    for (int i = 0; i < n;) {
        int j = i + 1, k = i;
        res[i] = i;
        while (j < n && !(s[j] < s[k])) {
            if (s[k] < s[j]) res[j] = k = i;
            else res[j] = res[k] + j - k, k++;
            j++;
        }
        while (i <= k) i += j - k;
    }
    return res;
}

// 文字 0, ..., k-1 の、長さ n 以下の Lyndon 語 w を辞書順に f(w) に渡す
template <typename F>
void enumerate_lyndon_words(int k, int n, F f) {
    if (k <= 0 || n <= 0) return;
    vector<int> w = {-1};
    while (!w.empty()) {
        w.back()++;
        f(as_const(w));
        int m = w.size();
        while ((int)w.size() < n) w.push_back(w[w.size() - m]);
        while (!w.empty() && w.back() == k - 1) w.pop_back();
    }
}

// 文字 0, ..., k-1 の長さ n の列が巡回的に 1 回ずつ現れる、長さ k^n の列 (辞書順最小)
vector<int> de_bruijn_sequence(int k, int n) {
    vector<int> res;
    enumerate_lyndon_words(k, n, [&](const vector<int>& w) {
        if (n % (int)w.size() == 0) res.insert(res.end(), w.begin(), w.end());
    });
    return res;
}
