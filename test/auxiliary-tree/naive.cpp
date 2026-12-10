// 親をたどる LCA で、集合に 2 頂点ずつの LCA を足し、変わらなくなるまで繰り返す。
// 各頂点の親は、祖先を順に見て最初に集合に入っているもの
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root;
        cin >> n >> root;
        vector<vector<pair<int, int>>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            g[u].push_back({v, w}), g[v].push_back({u, w});
        }
        vector<int> par(n, -1), dep(n, 0);
        vector<ll> dist(n, 0);
        vector<int> order = {root};
        vector<bool> seen(n, false);
        seen[root] = true;
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (auto [u, w] : g[v]) if (!seen[u]) seen[u] = true, par[u] = v, dep[u] = dep[v] + 1, dist[u] = dist[v] + w, order.push_back(u);
        }
        auto lca = [&](int a, int b) {
            while (dep[a] > dep[b]) a = par[a];
            while (dep[b] > dep[a]) b = par[b];
            while (a != b) a = par[a], b = par[b];
            return a;
        };
        int q;
        cin >> q;
        while (q--) {
            int k;
            cin >> k;
            set<int> s;
            for (int i = 0; i < k; i++) { int v; cin >> v; s.insert(v); }
            for (bool upd = true; upd;) {
                upd = false;
                vector<int> cur(s.begin(), s.end());
                for (int a : cur) for (int b : cur) if (s.insert(lca(a, b)).second) upd = true;
            }
            for (int v : s) {
                int p = par[v];
                while (p >= 0 && !s.count(p)) p = par[p];
                printf("%d:%d:%lld ", v, p, dist[v]);
            }
            printf("\n");
        }
    }
}
