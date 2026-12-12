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
#include "../../Graph/level-ancestor.hpp"

// 各クエリで la(u, k), lca(u, v), dist(u, v), jump(u, v, k) を出す
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, root, m, dir, q;
        scanf("%d %d %d %d %d", &n, &root, &m, &dir, &q);
        Graph<int> g(n);
        rep(i, m) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (dir) g.add_d_edge(u, v);
            else g.add_edge(u, v);
        }
        LevelAncestor<int> t(g, root);
        rep(i, q) {
            int u, v, k;
            scanf("%d %d %d", &u, &v, &k);
            printf("%d %d %d %d\n", t.la(u, k), t.lca(u, v), t.dist(u, v), t.jump(u, v, k));
        }
    }
}
