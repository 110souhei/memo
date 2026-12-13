// Misc/knuth-optimization.hpp
// Knuth ループ最適化を利用した区間DP

// 返り値が dp[0][n] を高速に計算する
template <class W>
ll knuth_dp(int n, W w) {
    if (n == 0) return 0;                 // 空の場合
    // dp[i][j] は区間 [i, j) の最小コスト
    vector<vector<ll>> dp(n + 1, vector<ll>(n + 1, INF));
    // opt[i][j] は dp[i][j] が最小になる分割点 k
    vector<vector<int>> opt(n + 1, vector<int>(n + 1, -1));

    // 長さ 1 の区間は 0 で、opt は i+1 とする
    for (int i = 0; i < n; ++i) {
        dp[i][i + 1] = 0;
        opt[i][i + 1] = i + 1;
    }

    // 区間の長さを伸ばしながら DP
    for (int len = 2; len <= n; ++len) {          // len は j-i
        for (int i = 0; i + len <= n; ++i) {
            int j = i + len;

            ll best = INF;
            int bestk = -1;

            int start = opt[i][j - 1];          // 左端の最適分割点
            int end   = opt[i + 1][j];          // 右端の最適分割点
            // 事前にそれらが定義されているはず。ただし安全のため
            if (start == -1) start = i + 1;
            if (end == -1)   end   = j - 1;

            // Clamp to the legal range [i+1, j-1]
            start = max(start, i + 1);
            end   = min(end, j - 1);

            for (int k = start; k <= end; ++k) {
                ll val = dp[i][k] + dp[k][j] + w(i, j);
                if (val < best) {
                    best = val;
                    bestk = k;
                }
            }

            dp[i][j] = best;
            opt[i][j] = bestk;
        }
    }
    return dp[0][n];
}
