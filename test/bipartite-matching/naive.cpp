// 最大マッチングは「左の頂点を順に見て、使った右の頂点の集合」の bit DP。
// 一般のグラフ版は、彩色を全通り試して二部グラフか調べ、辺の部分集合の bit DP で最大マッチングを求める
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, E;
        cin >> n >> m >> E;
        vector<vector<bool>> adj(n, vector<bool>(m, false));
        for (int i = 0; i < E; i++) {
            int l, r;
            cin >> l >> r;
            adj[l][r] = true;
        }
        vector<int> dp(1 << m, -1);
        dp[0] = 0;
        for (int l = 0; l < n; l++) {
            vector<int> nd = dp;
            for (int s = 0; s < (1 << m); s++) {
                if (dp[s] < 0) continue;
                for (int r = 0; r < m; r++) if (adj[l][r] && !(s >> r & 1)) nd[s | 1 << r] = max(nd[s | 1 << r], dp[s] + 1);
            }
            dp = nd;
        }
        printf("%d\n", *max_element(dp.begin(), dp.end()));

        int N, M;
        cin >> N >> M;
        vector<pair<int, int>> es(M);
        for (auto& [u, v] : es) cin >> u >> v;
        bool bip = false;
        for (int c = 0; c < (1 << N) && !bip; c++) {
            bool ok = true;
            for (auto [u, v] : es) if ((c >> u & 1) == (c >> v & 1)) ok = false;
            bip = ok;
        }
        if (!bip) {
            printf("-1\n");
            continue;
        }
        // 頂点の使用集合での DP: 最小の番号の未使用頂点を、使わないか、隣と組ませる
        vector<int> f(1 << N, 0);
        for (int s = (1 << N) - 1; s >= 0; s--) {
            int v = 0;
            while (v < N && (s >> v & 1)) v++;
            if (v == N) continue;
            int best = f[s | 1 << v];
            for (auto [a, b] : es) {
                int w = a == v ? b : b == v ? a : -1;
                if (w >= 0 && !(s >> w & 1)) best = max(best, f[s | 1 << v | 1 << w] + 1);
            }
            f[s] = best;
        }
        printf("%d\n", f[0]);
    }
}
