// j = 0, 1, ... の順に、b[j] と等しい a の位置のビット列 (|a| ビット) を f(j, mask) に渡す。
// a に多く出る値 (|a| / 64 回以上) は先に作っておき、少ない値はその都度立てて消す (メモリ O(|a|))
template <typename S, typename F>
void for_each_match_mask(const S& a, const S& b, F f) {
    using T = typename S::value_type;
    int n = a.size(), m = b.size(), W = (n + 63) >> 6;
    vector<T> xs(a.begin(), a.end());
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int k = xs.size();
    auto id = [&](const T& v) {
        int i = lower_bound(xs.begin(), xs.end(), v) - xs.begin();
        return i < k && xs[i] == v ? i : -1;
    };
    vector<int> ia(n), st(k + 1, 0), ps(n), dense(k, -1);
    for (int i = 0; i < n; i++) st[(ia[i] = id(a[i])) + 1]++;
    for (int c = 0; c < k; c++) st[c + 1] += st[c];
    {
        vector<int> cur(st.begin(), st.end() - 1);
        for (int i = 0; i < n; i++) ps[cur[ia[i]]++] = i;
    }
    int d = 0;
    for (int c = 0; c < k; c++) if (st[c + 1] - st[c] >= W) dense[c] = d++;
    vector<uint64_t> big((size_t)d * W, 0), tmp(W, 0), zero(W, 0);
    for (int c = 0; c < k; c++) if (dense[c] >= 0) {
        for (int t = st[c]; t < st[c + 1]; t++) big[(size_t)dense[c] * W + (ps[t] >> 6)] |= 1ull << (ps[t] & 63);
    }
    for (int j = 0; j < m; j++) {
        int c = id(b[j]);
        if (c < 0) f(j, zero.data());
        else if (dense[c] >= 0) f(j, big.data() + (size_t)dense[c] * W);
        else {
            for (int t = st[c]; t < st[c + 1]; t++) tmp[ps[t] >> 6] |= 1ull << (ps[t] & 63);
            f(j, tmp.data());
            for (int t = st[c]; t < st[c + 1]; t++) tmp[ps[t] >> 6] = 0;
        }
    }
}

// LCS の DP の 1 行を進める。s のビット i は dp[i + 1] - dp[i] (0 か 1)。t = s でもよい
inline void lcs_bit_step(const uint64_t* s, uint64_t* t, const uint64_t* mk, int W) {
    uint64_t top = 1, br = 0;
    for (int k = 0; k < W; k++) {
        uint64_t x = mk[k] | s[k], y = s[k] << 1 | top;
        top = s[k] >> 63;
        uint64_t z = x - y, w = z - br;
        br = (x < y) | (z < br);
        t[k] = x & ~w;
    }
}

template <typename S>
int lcs_length(const S& a, const S& b) {
    if (a.size() < b.size()) return lcs_length(b, a);
    int W = (a.size() + 63) >> 6, res = 0;
    vector<uint64_t> s(W, 0);
    for_each_match_mask(a, b, [&](int, const uint64_t* mk) { lcs_bit_step(s.data(), s.data(), mk, W); });
    for (uint64_t x : s) res += __builtin_popcountll(x);
    return res;
}

// 各行のビット列を全部持って復元する。メモリ |a| |b| / 8 バイト
template <typename S>
S lcs(const S& a, const S& b) {
    if (a.size() < b.size()) return lcs(b, a);
    int n = a.size(), m = b.size(), W = (n + 63) >> 6;
    vector<uint64_t> rows((size_t)(m + 1) * W, 0);
    for_each_match_mask(a, b, [&](int j, const uint64_t* mk) {
        lcs_bit_step(rows.data() + (size_t)j * W, rows.data() + (size_t)(j + 1) * W, mk, W);
    });
    S res;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) res.push_back(a[i - 1]), i--, j--;
        else if (rows[(size_t)j * W + ((i - 1) >> 6)] >> ((i - 1) & 63) & 1) j--;
        else i--;
    }
    reverse(res.begin(), res.end());
    return res;
}

template <typename S>
int edit_distance(const S& a, const S& b) {
    int n = a.size(), m = b.size();
    vector<int> dp(m + 1);
    iota(dp.begin(), dp.end(), 0);
    for (int i = 0; i < n; i++) {
        int diag = dp[0];
        dp[0] = i + 1;
        for (int j = 0; j < m; j++) {
            int up = dp[j + 1];
            dp[j + 1] = min({up + 1, dp[j] + 1, diag + (a[i] == b[j] ? 0 : 1)});
            diag = up;
        }
    }
    return dp[m];
}

// Myers のビット並列。vp, vn のビット i は D[i + 1] - D[i] が +1, -1 か
template <typename S>
int edit_distance_myers(const S& a, const S& b) {
    if (a.size() < b.size()) return edit_distance_myers(b, a);
    int n = a.size(), W = (n + 63) >> 6, res = n;
    if (n == 0) return 0;
    vector<uint64_t> vp(W, ~0ull), vn(W, 0);
    uint64_t last = 1ull << ((n - 1) & 63);
    for_each_match_mask(a, b, [&](int, const uint64_t* eq) {
        uint64_t ca = 0, hpc = 1, hnc = 0;
        for (int k = 0; k < W; k++) {
            uint64_t e = eq[k], p = vp[k], q = vn[k];
            uint64_t xv = e | q, t = e & p, s = t + p, c1 = s < t;
            s += ca;
            ca = c1 | (s < ca);
            uint64_t xh = (s ^ p) | e, hp = q | ~(xh | p), hn = p & xh;
            if (k == W - 1) res += (hp & last ? 1 : 0) - (hn & last ? 1 : 0);
            uint64_t hp2 = hp << 1 | hpc, hn2 = hn << 1 | hnc;
            hpc = hp >> 63, hnc = hn >> 63;
            vp[k] = hn2 | ~(xv | hp2);
            vn[k] = hp2 & xv;
        }
    });
    return res;
}
