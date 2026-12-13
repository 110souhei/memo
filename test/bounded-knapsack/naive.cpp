// 何も使わずに完全に列挙的に 0-1 背包を解く
// 各テストケースについて、容量 0〜W までの最大価値を
// 再帰的にすべて試すよりも簡単に行える簡易 0-1 背包

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const long long INF = -(1LL << 60);
    while (T--) {
        // 可能な空白行は読み飛ばす
        long long W;
        int n;
        cin >> W >> n;
        vector<array<long long,3>> items(n);
        for (int i = 0; i < n; ++i) {
            cin >> items[i][0] >> items[i][1] >> items[i][2]; // w v c
        }

        vector<long long> dp(W + 1, INF);
        dp[0] = 0;
        for (auto &it : items) {
            long long w = it[0], v = it[1], c = it[2];
            for (int cnt = 0; cnt < c; ++cnt) {
                for (long long j = W; j >= w; --j) {
                    if (dp[j - w] != INF) {
                        dp[j] = max(dp[j], dp[j - w] + v);
                    }
                }
            }
        }

        long long best = INF;
        for (long long j = 0; j <= W; ++j) {
            best = max(best, dp[j]);
            cout << best;
            if (j != W) cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}
