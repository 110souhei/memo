// 直線的なO(N^3) DPでMerge Stones（石をまとめる）問題を解く naïve 実装
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        // 空行を読み飛ばす（存在する場合）
        string line;
        while (cin.peek() == '\n') cin.get();
        // N を読み込む
        int N;
        cin >> N;
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) cin >> a[i];

        if (N <= 1) {
            cout << 0 << '\n';
            continue;
        }

        // prefix sums
        vector<ll> sum(N + 1, 0);
        for (int i = 0; i < N; ++i) sum[i + 1] = sum[i] + a[i];
        auto rangeSum = [&](int l, int r) { // [l, r)
            return sum[r] - sum[l];
        };

        // dp[l][r] for 0 <= l < r <= N, dp[l][l+1] = 0
        vector<vector<ll>> dp(N + 1, vector<ll>(N + 1, 0));

        for (int len = 2; len <= N; ++len) {
            for (int l = 0; l + len <= N; ++l) {
                int r = l + len;
                ll best = LLONG_MAX;
                for (int k = l + 1; k < r; ++k) { // split point
                    ll cur = dp[l][k] + dp[k][r] + rangeSum(l, r);
                    if (cur < best) best = cur;
                }
                dp[l][r] = best;
            }
        }

        cout << dp[0][N] << '\n';
    }
    return 0;
}
