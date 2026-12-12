// 頂点 0 を含む側の集合 S を全部試し、S をまたぐ辺の重みの和で、S の内と外の全頂点対の最小値を更新する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> us(m), vs(m);
        vector<ll> ws(m);
        for (int i = 0; i < m; i++) cin >> us[i] >> vs[i] >> ws[i];
        vector<vector<ll>> best(n, vector<ll>(n, LLONG_MAX));
        for (int s = 1; s < (1 << n); s += 2) {
            ll cut = 0;
            for (int i = 0; i < m; i++) {
                if ((s >> us[i] & 1) != (s >> vs[i] & 1)) cut += ws[i];
            }
            for (int u = 0; u < n; u++) {
                for (int v = 0; v < n; v++) {
                    if ((s >> u & 1) != (s >> v & 1)) best[u][v] = min(best[u][v], cut);
                }
            }
        }
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) printf("%lld ", best[u][v]);
        }
        puts("");
    }
}
