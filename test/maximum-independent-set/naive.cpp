// 愚直解: 頂点の部分集合をすべて調べる。ok[S] = ok[S - v] かつ v (S の最小の頂点) が S の頂点と隣接しない (自己ループも隣接とみなす)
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
            adj[u] |= 1 << v, adj[v] |= 1 << u;
        }
        vector<char> ok(1 << n, 0);
        ok[0] = 1;
        int best = 0;
        for (int s = 1; s < (1 << n); s++) {
            int v = __builtin_ctz(s);
            ok[s] = ok[s ^ (1 << v)] && !(adj[v] & s);
            if (ok[s]) best = max(best, __builtin_popcount(s));
        }
        printf("%d\n", best);
    }
}
