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
#include "../../Graph/kruskal.hpp"

// 最小全域森のコストと辺の本数。返った辺が森で、コストの和が合っているかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<ll> g(n);
        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            g.add_edge(u, v, w);
        }
        auto [cost, es] = kruskal(g);
        vector<int> par(n);
        iota(par.begin(), par.end(), 0);
        function<int(int)> f = [&](int x) { return par[x] == x ? x : par[x] = f(par[x]); };
        ll s = 0;
        for (auto& e : es) {
            if (f(e.from) == f(e.to)) puts("BAD cycle");
            par[f(e.from)] = f(e.to);
            s += e.cost;
        }
        if (s != cost) puts("BAD cost");
        printf("%lld %d\n", cost, (int)es.size());
    }
}
