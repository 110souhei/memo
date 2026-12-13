// Karp のアルゴリズムで有向グラフの最小平均重み閉路を求める

// gcd を求めるヘルパー (std::gcd が利用できない環境でも動く)
inline ll gcdll(ll a, ll b) {
    if (a == 0) return b;
    if (b == 0) return a;
    // 正規化
    a = llabs(a);
    b = llabs(b);
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

pair<ll, ll> minimum_mean_cycle(int n,
                                 const vector<tuple<int, int, ll>>& edges) {
    // ほぼ無限大を表す値
    // dp[k][v] : 長さ k の走行が頂点 v で終わる最小コスト
    vector<vector<ll>> dp(n + 1, vector<ll>(n, INF));
    for (int v = 0; v < n; ++v) dp[0][v] = 0;

    // dp を更新
    for (int k = 1; k <= n; ++k) {
        for (const auto& e : edges) {
            int u, v;
            ll w;
            tie(u, v, w) = e;
            if (dp[k - 1][u] == INF) continue;
            ll cand = dp[k - 1][u] + w;
            if (cand < dp[k][v]) dp[k][v] = cand;
        }
    }

    // 「最大平均」を求める（Karp の式）
    bool has_cycle = false;
    ll best_num = 0, best_den = 1; // 最小平均を保持
    for (int v = 0; v < n; ++v) {
        if (dp[n][v] == INF) continue; // この頂点で長さ n の走行が存在しない

        has_cycle = true;
        ll local_max_num = -INF, local_max_den = 1;
        for (int k = 0; k <= n - 1; ++k) {
            if (dp[k][v] == INF) continue;
            ll num = dp[n][v] - dp[k][v];
            int den = n - k;
            // 比較: num/den > local_max_num/local_max_den ?
            __int128 left = (__int128)num * local_max_den;
            __int128 right = (__int128)local_max_num * den;
            if (left > right) {
                local_max_num = num;
                local_max_den = den;
            }
        }

        // ここで local_max_num/local_max_den は頂点 v に到達するすべてのサイクルの最大平均
        // それらの中から最小を取る
        if (!best_num && best_den == 1) { // 最初のサイクル
            best_num = local_max_num;
            best_den = local_max_den;
        } else {
            // best_num/best_den  > local_max_num/local_max_den ?
            __int128 left = (__int128)best_num * local_max_den;
            __int128 right = (__int128)local_max_num * best_den;
            if (left > right) {
                best_num = local_max_num;
                best_den = local_max_den;
            }
        }
    }

    if (!has_cycle) return {0, 0};

    // 分数を約分
    ll g = gcdll(llabs(best_num), best_den);
    best_num /= g;
    best_den /= g;
    return {best_num, best_den};
}
