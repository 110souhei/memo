#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/graph-template.hpp"
#include "../../Graph/hld.hpp"

// 各クエリで lca, dist, la(u, k), 頂点パス和, 辺パス和 (辺の値 = 子の頂点の値), u の部分木和
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root, q;
        cin >> n >> root >> q;
        Graph<int> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            g.add_edge(u, v);
        }
        vector<ll> val(n);
        for (auto& x : val) cin >> x;
        HLD<int> h(g, root);
        vector<ll> acc(n + 1, 0);
        for (int i = 0; i < n; i++) acc[i + 1] = acc[i] + val[h.order[i]];
        auto sum = [&](const vector<pair<int, int>>& iv) {
            ll s = 0;
            for (auto [l, r] : iv) s += acc[r] - acc[l];
            return s;
        };
        while (q--) {
            int u, v, k;
            cin >> u >> v >> k;
            auto [l, r] = h.subtree(u);
            printf("%d %d %d %lld %lld %lld\n", h.lca(u, v), h.dist(u, v), h.la(u, k), sum(h.path(u, v)), sum(h.path(u, v, true)), acc[r] - acc[l]);
        }
    }
}
