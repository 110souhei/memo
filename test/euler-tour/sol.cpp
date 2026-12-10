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
#include "../../Graph/euler-tour.hpp"

// 出力: in / out / par / depth / dist / order / is_ancestor の全組の 0/1 (N <= 40 のときだけ)
int main() {
    int n, m, root;
    cin >> n >> m >> root;
    Graph<ll> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }
    EulerTour<ll> et(g, root);
    for (int x : et.in) printf("%d ", x);
    printf("\n");
    for (int x : et.out) printf("%d ", x);
    printf("\n");
    for (int x : et.par) printf("%d ", x);
    printf("\n");
    for (int x : et.depth) printf("%d ", x);
    printf("\n");
    for (ll x : et.dist) printf("%lld ", x);
    printf("\n");
    for (int x : et.order) printf("%d ", x);
    printf("\n");
    if (n <= 40) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) printf("%d", (int)et.is_ancestor(u, v));
            printf("\n");
        }
    }
}
