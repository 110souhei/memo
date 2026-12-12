// 愚直解: 辺を 1 本足すごとに到達可能性 (N ≤ 64 の bit 集合) を更新し、
// 互いに到達できる 2 頂点を同じ成分として、時刻と X を数え直す
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const long long MOD = 998244353;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<long long> x(n);
        for (auto& v : x) scanf("%lld", &v);
        vector<int> a(m), b(m);
        for (int i = 0; i < m; i++) scanf("%d %d", &a[i], &b[i]);
        vector<ull> reach(n);   // reach[u] の bit v: u から v に行ける
        for (int u = 0; u < n; u++) reach[u] = 1ull << u;
        auto same = [&](int u, int v) { return (reach[u] >> v & 1) && (reach[v] >> u & 1); };
        vector<int> t(m, m);
        vector<long long> X(m);
        for (int i = 0; i < m; i++) {
            for (int u = 0; u < n; u++) if (reach[u] >> a[i] & 1) reach[u] |= reach[b[i]];
            for (int j = 0; j <= i; j++) if (t[j] == m && same(a[j], b[j])) t[j] = i;
            long long s = 0;
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (same(u, v)) s = (s + x[u] * x[v]) % MOD;
            X[i] = s;
        }
        for (int i = 0; i < m; i++) printf("%d%c", t[i], i + 1 < m ? ' ' : '\n');
        if (m == 0) puts("");
        for (int i = 0; i < m; i++) printf("%lld%c", X[i], i + 1 < m ? ' ' : '\n');
        if (m == 0) puts("");
    }
}
