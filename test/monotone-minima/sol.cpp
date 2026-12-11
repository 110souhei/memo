#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/monotone-minima.hpp"

// 出力: 各行の最小値の列 / dp[0..n] / k = 1..n でちょうど k 辺の最小コスト
// 範囲外の (i, j) で関数を呼んだら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int h, w;
        cin >> h >> w;
        vector<vector<ll>> a(h, vector<ll>(w));
        rep(i, h) rep(j, w) cin >> a[i][j];
        bool bad = false;
        auto res = monotone_minima(h, w, [&](int i, int j) {
            if (i < 0 || i >= h || j < 0 || j >= w) {
                bad = true;
                return 0LL;
            }
            return a[i][j];
        });
        if (bad) puts("BAD minima range");
        rep(i, h) printf("%d ", res[i]);
        puts("");

        int n;
        cin >> n;
        vector<vector<ll>> c(n + 1, vector<ll>(n + 1, 0));
        ll cmax = 0;
        rep(i, n) for (int j = i + 1; j <= n; j++) cin >> c[i][j], cmax = max(cmax, llabs(c[i][j]));
        auto cost = [&](int i, int j) {
            if (i < 0 || j > n || i >= j) {
                bad = true;
                return 0LL;
            }
            return c[i][j];
        };
        auto dp = monge_shortest_path(n, cost);
        if (bad) puts("BAD path range");
        for (ll x : dp) printf("%lld ", x);
        puts("");
        for (int k = 1; k <= n; k++) printf("%lld ", monge_k_edge_shortest_path(n, k, cost, cmax));
        if (bad) puts("BAD k-edge range");
        puts("");
    }
}
