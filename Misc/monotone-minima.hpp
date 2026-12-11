// h × w 行列 (要素は f(i, j)) の各行の最小値の列 (同じなら最も左)。その列が行について単調非減少であること
template <typename F>
vector<int> monotone_minima(int h, int w, F f) {
    vector<int> res(h);
    // 行 [lo, hi) の答えは列 [l, r] にある
    auto dfs = [&](auto&& self, int lo, int hi, int l, int r) -> void {
        if (lo >= hi) return;
        int m = (lo + hi) / 2, best = l;
        auto v = f(m, l);
        for (int j = l + 1; j <= r; j++) {
            auto x = f(m, j);
            if (x < v) v = x, best = j;
        }
        res[m] = best;
        self(self, lo, m, l, best);
        self(self, m + 1, hi, best, r);
    };
    if (h > 0) dfs(dfs, 0, h, 0, w - 1);
    return res;
}

// dp[0] = 0, dp[j] = min_{0 <= i < j} dp[i] + c(i, j) (j = 1, ..., n)。c は Monge
// len[j] は dp[j] を与える路の辺の数の最小値。簡易版 LARSCH で O(n log n)
template <typename T, typename F>
void monge_shortest_path_impl(int n, F c, vector<T>& dp, vector<int>& len) {
    dp.assign(n + 1, T(0));
    len.assign(n + 1, 0);
    vector<int> arg(n + 1, -1);   // arg[j]: 今の dp[j] を与える i (まだなければ -1)
    arg[0] = 0;
    auto relax = [&](int i, int j) {
        if (i >= j) return;
        T v = dp[i] + c(i, j);
        if (arg[j] < 0 || v < dp[j] || (v == dp[j] && len[i] + 1 < len[j])) dp[j] = v, len[j] = len[i] + 1, arg[j] = i;
    };
    // dp[0..l] は確定していて、arg[r] は i <= l の中での最良
    auto dfs = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        for (int i = arg[l]; i <= arg[r]; i++) relax(i, m);
        self(self, l, m);
        for (int i = l + 1; i <= m; i++) relax(i, r);
        self(self, m, r);
    };
    if (n == 0) return;
    relax(0, n);
    dfs(dfs, 0, n);
}

template <typename F>
auto monge_shortest_path(int n, F c) {
    using T = decay_t<decltype(c(0, 1))>;
    vector<T> dp;
    vector<int> len;
    monge_shortest_path_impl<T>(n, c, dp, len);
    return dp;
}

// 0 から n へちょうど k 辺 (1 <= k <= n) で行く路の最小コスト (Alien DP)。T は整数型で |c(i, j)| <= cmax
template <typename F, typename T>
T monge_k_edge_shortest_path(int n, int k, F c, T cmax) {
    vector<T> dp;
    vector<int> len;
    auto run = [&](T lambda) { monge_shortest_path_impl<T>(n, [&](int i, int j) { return T(c(i, j)) + lambda; }, dp, len); };
    // 傾き g(k+1) - g(k) は [-3 cmax, 3 cmax] にある。len(lambda) <= k となる最小の lambda を探す
    T lo = -3 * cmax - 1, hi = 3 * cmax;
    while (hi - lo > 1) {
        T mid = lo + (hi - lo) / 2;
        run(mid);
        if (len[n] <= k) hi = mid;
        else lo = mid;
    }
    run(hi);
    return dp[n] - hi * k;
}
