// File: Misc/bounded-knapsack.hpp
// バウンデッドナップサック（各重量の余りクラスごとにモノトニックデックを使った O(NW) 実装）

vector<long long> bounded_knapsack(int W, const vector<array<long long, 3>>& items) {
    static const ll NEG = -(1LL << 60);          // 欠けた場合の負の無限大
    vector<long long> dp(W + 1, NEG);
    dp[0] = 0;                                   // 重量0で価値0

    for (const auto &it : items) {
        long long w = it[0];
        long long v = it[1];
        long long k = it[2];
        if (k == 0) continue;                    // 使わないアイテムはスキップ

        vector<long long> ndp = dp;              // 新しい DP を作る
        int wi = static_cast<int>(w);

        for (int r = 0; r < wi; ++r) {           // 余り r のクラスを処理
            deque<pair<int, long long>> dq;      // (t, dp[r+t*w] - t*v)
            // r must not exceed W, otherwise there is no capacity for this residue
            if (W < r) continue;
            int max_t = (W - r) / wi;           // 最大 t で r + t*w <= W

            for (int t = 0; t <= max_t; ++t) {
                int pos = r + t * wi;           // 実際の容量
                long long cur = dp[pos] - t * v;

                // モノトニックデックに挿入
                while (!dq.empty() && dq.back().second <= cur) dq.pop_back();
                dq.emplace_back(t, cur);

                // ウィンドウ外のインデックスは除去
                while (!dq.empty() && dq.front().first < t - k) dq.pop_front();

                // t での最適解を採用
                ndp[pos] = dq.front().second + t * v;
            }
        }

        dp.swap(ndp);
    }

    // ---- ここから追加 ----
    // 要件: dp[c] は 「重量 ≤ c で得られる最大価値」 であるべき
    // したがって dp を前方最大化
    for (int i = 1; i <= W; ++i) {
        if (dp[i] < dp[i-1]) dp[i] = dp[i-1];
    }
    // ---- ここまで追加 ----

    return dp;                                   // dp[c] は容量 c までの最大価値
}
