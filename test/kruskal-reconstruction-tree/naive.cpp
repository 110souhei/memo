// すべてのクエリについて、全点を結んだ状態を毎回作り直し、結合判定と
// 最小最大辺重みを重み順に union‑find で調べて答える最も正直な解です
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<tuple<int,int,long long>> E;
        E.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v; long long w;
            cin >> u >> v >> w;
            E.emplace_back(u, v, w);
        }
        int q; cin >> q;

        // 边按权重升序一次性排序，供后面查询复用
        vector<tuple<int,int,long long>> sortedE = E;
        sort(sortedE.begin(), sortedE.end(),
             [](const auto& a, const auto& b){ return get<2>(a) < get<2>(b); });

        for (int i = 0; i < q; ++i) {
            int type, u, v;
            cin >> type >> u >> v;
            vector<int> parent(n);
            iota(parent.begin(), parent.end(), 0);
            function<int(int)> find = [&](int x){ return parent[x] == x ? x : parent[x] = find(parent[x]); };
            auto unite = [&](int a, int b){ a = find(a); b = find(b); if (a != b) parent[b] = a; };

            if (type == 1) { // connected?
                for (auto [a, b, w] : E) unite(a, b);
                cout << (find(u) == find(v) ? 1 : 0) << '\n';
            } else { // bottleneck
                if (u == v) { cout << 0 << '\n'; continue; }
                long long ans = -1;
                for (auto [a, b, w] : sortedE) {
                    unite(a, b);
                    if (find(u) == find(v)) { ans = w; break; }
                }
                cout << ans << '\n';
            }
        }
    }
    return 0;
}
