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
#include "../../Graph/auxiliary-tree.hpp"

// 出力: クエリごとに補助木の「頂点:親:根からの距離」を頂点番号の順に
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root;
        cin >> n >> root;
        Graph<ll> g(n);
        rep(i, n - 1) {
            int u, v, w;
            cin >> u >> v >> w;
            g.add_edge(u, v, w);
        }
        AuxiliaryTree<ll> at(g, root);
        int q;
        cin >> q;
        while (q--) {
            int k;
            cin >> k;
            vector<int> vs(k);
            for (auto& v : vs) cin >> v;
            auto [ws, par] = at.build(vs);
            if (par[0] != -1) puts("BAD root");
            for (int i = 1; i < (int)ws.size(); i++) if (par[i] < 0 || at.in[ws[i - 1]] >= at.in[ws[i]]) puts("BAD order");
            vector<tuple<int, int, ll>> out;
            rep(i, (int)ws.size()) out.emplace_back(ws[i], par[i], at.dist[ws[i]]);
            sort(out.begin(), out.end());
            for (auto [v, p, d] : out) printf("%d:%d:%lld ", v, p, d);
            printf("\n");
        }
    }
}
