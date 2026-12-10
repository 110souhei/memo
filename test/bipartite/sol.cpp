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
#include "../../Graph/bipartite.hpp"

// 二部グラフなら YES (塗り分けが正しいかも確かめる)、でなければ NO
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        vector<pair<int, int>> es(m);
        for (auto& [u, v] : es) {
            cin >> u >> v;
            g.add_edge(u, v);
        }
        auto c = bipartite_coloring(g);
        if (c.empty()) {
            puts("NO");
            continue;
        }
        for (auto [u, v] : es) if (c[u] == c[v]) puts("BAD coloring");
        puts("YES");
    }
}
