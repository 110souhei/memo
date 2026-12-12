#include <bits/stdc++.h>
using namespace std;

// 愚直解: 辺の部分集合を全部試す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m;
        vector<array<long long, 3>> e(m);
        for (auto& [u, v, w] : e) cin >> u >> v >> w;
        cin >> k;
        vector<int> t(k);
        for (int& x : t) cin >> x;
        const long long NONE = LLONG_MAX;
        // best[mask][v]: v の連結成分に入るターミナルがちょうど mask のときの最小の重み
        vector<vector<long long>> best(1 << k, vector<long long>(n, NONE));
        long long all = NONE, forest = NONE;
        for (int s = 0; s < 1 << m; s++) {
            vector<int> c(n);
            iota(c.begin(), c.end(), 0);
            long long sum = 0;
            for (int i = 0; i < m; i++) {
                if (!(s >> i & 1)) continue;
                sum += e[i][2];
                int a = c[e[i][0]], b = c[e[i][1]];
                if (a != b) for (int& x : c) if (x == a) x = b;
            }
            bool one = true, pairs = true;
            for (int i = 1; i < k; i++) if (c[t[i]] != c[t[0]]) one = false;
            for (int i = 0; i + 1 < k; i += 2) if (c[t[i]] != c[t[i + 1]]) pairs = false;
            if (one) all = min(all, sum);
            if (pairs) forest = min(forest, sum);
            vector<int> mask(n);
            for (int i = 0; i < k; i++) mask[c[t[i]]] |= 1 << i;
            for (int v = 0; v < n; v++) {
                long long& b = best[mask[c[v]]][v];
                b = min(b, sum);
            }
        }
        auto out = [&](long long x) { printf("%lld ", x == NONE ? -1 : x); };
        out(all), out(forest);
        for (int s = 0; s < 1 << k; s++) {
            for (int v = 0; v < n; v++) {
                long long r = NONE;
                for (int u = s; u < 1 << k; u++) if ((u & s) == s) r = min(r, best[u][v]);
                out(r);
            }
        }
        puts("");
    }
}
