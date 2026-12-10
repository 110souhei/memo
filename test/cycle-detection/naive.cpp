// 有向: 入次数 0 の頂点を消していき、消えない頂点が残れば閉路あり。
// 無向: 辺の数が「頂点数 - 連結成分数」より多ければ閉路あり
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, directed;
        cin >> n >> m >> directed;
        vector<pair<int, int>> es(m);
        for (auto& [u, v] : es) cin >> u >> v;
        bool cyc;
        if (directed) {
            vector<int> indeg(n, 0);
            vector<bool> done(n, false);
            for (auto [u, v] : es) indeg[v]++;
            int cnt = 0;
            for (bool upd = true; upd;) {
                upd = false;
                for (int v = 0; v < n; v++) {
                    if (done[v] || indeg[v]) continue;
                    done[v] = true, cnt++, upd = true;
                    for (auto [a, b] : es) if (a == v) indeg[b]--;
                }
            }
            cyc = cnt < n;
        } else {
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
            int comp = n;
            for (auto [u, v] : es) if (f(u) != f(v)) p[f(u)] = f(v), comp--;
            cyc = m > n - comp;
        }
        printf("%d\n", cyc ? 1 : 0);
    }
}
