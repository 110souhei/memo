// 愚直解: 頂点の集合の bit DP。dp[S] = S の誘導部分グラフの最大マッチング
// S の最小の頂点 i を使わないか、S の中の隣接頂点 j と組むか。O(2^n n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> adj(n, 0);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            if (u != v) adj[u] |= 1 << v, adj[v] |= 1 << u;
        }
        vector<int> dp(1 << n, 0);
        for (int S = 1; S < (1 << n); S++) {
            int i = __builtin_ctz(S), R = S ^ (1 << i);
            dp[S] = dp[R];
            for (int J = R & adj[i]; J; J &= J - 1) dp[S] = max(dp[S], 1 + dp[R ^ (J & -J)]);
        }
        printf("%d\n", dp[(1 << n) - 1]);
    }
}
