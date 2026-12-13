// ブラウトフォースで整数分割数を計算する
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n; // 空白行はスキップされる
        vector<long long> dp(n + 1, 0);
        dp[0] = 1;
        for (int k = 1; k <= n; ++k) {
            for (int i = k; i <= n; ++i) {
                dp[i] += dp[i - k];
                if (dp[i] >= MOD) dp[i] -= MOD;
            }
        }
        for (int i = 0; i <= n; ++i) {
            if (i) cout << ' ';
            cout << dp[i];
        }
        cout << '\n';
    }
    return 0;
}
