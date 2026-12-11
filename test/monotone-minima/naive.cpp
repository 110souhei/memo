// 各行を全部見る / O(n^2) の DP / 辺の数ごとの O(n^3) の DP
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int h, w;
        cin >> h >> w;
        for (int i = 0; i < h; i++) {
            int best = 0;
            vector<ll> r(w);
            for (auto& x : r) cin >> x;
            for (int j = 1; j < w; j++) if (r[j] < r[best]) best = j;
            printf("%d ", best);
        }
        puts("");

        int n;
        cin >> n;
        vector<vector<ll>> c(n + 1, vector<ll>(n + 1, 0));
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) cin >> c[i][j];
        vector<ll> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        for (int j = 1; j <= n; j++) for (int i = 0; i < j; i++) dp[j] = min(dp[j], dp[i] + c[i][j]);
        for (ll x : dp) printf("%lld ", x);
        puts("");
        // f[k][j]: 0 から j へちょうど k 辺
        vector<vector<ll>> f(n + 1, vector<ll>(n + 1, LLONG_MAX));
        f[0][0] = 0;
        for (int k = 1; k <= n; k++) {
            for (int j = 1; j <= n; j++) for (int i = 0; i < j; i++) {
                if (f[k - 1][i] != LLONG_MAX) f[k][j] = min(f[k][j], f[k - 1][i] + c[i][j]);
            }
            printf("%lld ", f[k][n]);
        }
        puts("");
    }
}
