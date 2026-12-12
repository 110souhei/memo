template <typename T>
struct MongePathTree {
    vector<T> dist;
    vector<int> prev, cnt;   // 直前の頂点 (頂点 0 は -1) と、その最短路の辺の数

    vector<int> path(int v) const {
        vector<int> res;
        for (; v != -1; v = prev[v]) res.push_back(v);
        reverse(res.begin(), res.end());
        return res;
    }
};

// 同じ距離なら辺の数が少ない方を選ぶ (簡易版 LARSCH)
template <typename F>
auto monge_shortest_path_tree(int N, F w) {
    using T = common_type_t<decay_t<decltype(w(0, 1))>, ll>;
    MongePathTree<T> res{vector<T>(N + 1), vector<int>(N + 1, -1), vector<int>(N + 1)};
    auto &dist = res.dist;
    auto &prev = res.prev, &cnt = res.cnt;
    auto relax = [&](int i, int j) {
        T d = dist[i] + w(i, j);
        if (prev[j] == -1 || d < dist[j] || (d == dist[j] && cnt[i] + 1 < cnt[j])) {
            dist[j] = d;
            prev[j] = i;
            cnt[j] = cnt[i] + 1;
        }
    };
    // dist[0..l] は確定済みで、dist[r] は直前の頂点を 0..l に限った最適値
    auto solve = [&](auto &&self, int l, int r) -> void {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        for (int i = max(prev[l], 0); i <= prev[r]; i++) relax(i, m);
        self(self, l, m);
        for (int i = l + 1; i <= m; i++) relax(i, r);
        self(self, m, r);
    };
    if (N > 0) {
        relax(0, N);
        solve(solve, 0, N);
    }
    return res;
}

// g(k) = ちょうど k 本の最短距離 は k について凸。1 <= D <= N
template <typename F>
auto monge_d_edge_shortest_path(int N, int D, F w) {
    using T = common_type_t<decay_t<decltype(w(0, 1))>, ll>;
    static_assert(!is_floating_point_v<T>);
    const T whole = w(0, N);
    if (D == 1) return whole;
    if (D == N) {
        T sum = 0;
        rep(i, N) sum += w(i, i + 1);
        return sum;
    }
    // 傾きの最小値 g(2) - g(1) と最大値 g(N) - g(N - 1)
    T smin = T(w(0, 1)) + w(1, N) - whole, smax = T(w(0, 1)) + w(1, 2) - w(0, 2);
    for (int i = 2; i < N; i++) {
        smin = min(smin, T(w(0, i)) + w(i, N) - whole);
        smax = max(smax, T(w(i - 1, i)) + w(i, i + 1) - w(i - 1, i + 1));
    }
    // 最短路の辺の数 (の最小値) は lambda = lo で N (> D)、hi で 1 (<= D)。val は hi での最短距離
    T lo = -smax - 1, hi = -smin, val = whole + hi;
    while (hi - lo > 1) {
        T lambda = lo + (hi - lo) / 2;
        auto t = monge_shortest_path_tree(N, [&](int i, int j) { return T(w(i, j)) + lambda; });
        if (t.cnt[N] > D) {
            lo = lambda;
        } else {
            hi = lambda;
            val = t.dist[N];
            if (t.cnt[N] == D) break;
        }
    }
    return val - hi * D;
}
