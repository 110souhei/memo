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
#include "../../Graph/lca.hpp"

// 各クエリで lca, length, distance, la(u, k), jump(u, v, k) を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root, q;
        cin >> n >> root >> q;
        Graph<ll> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll c;
            cin >> u >> v >> c;
            g.add_edge(u, v, c);
        }
        LCA<ll> lca(g, root);
        while (q--) {
            int u, v, k;
            cin >> u >> v >> k;
            printf("%d %d %lld %d %d\n", lca.lca(u, v), lca.length(u, v), lca.distance(u, v), lca.la(u, k), lca.jump(u, v, k));
        }
    }
}
