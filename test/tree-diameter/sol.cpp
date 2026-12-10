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
#include "../../Graph/tree-diameter.hpp"

// 直径・半径・中心・離心数を出す。path が直径になっているかはここで確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root;
        cin >> n >> root;
        Graph<ll> g(n);
        map<pair<int, int>, ll> w;
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll c;
            cin >> u >> v >> c;
            g.add_edge(u, v, c);
            w[{u, v}] = w[{v, u}] = c;
        }
        TreeDiameter<ll> td(g, root);
        ll s = 0;
        for (int i = 0; i + 1 < (int)td.path.size(); i++) {
            auto it = w.find({td.path[i], td.path[i + 1]});
            if (it == w.end()) puts("BAD path");
            else s += it->second;
        }
        if (td.path.empty() || s != td.diameter) puts("BAD path length");
        printf("%lld %lld\n", td.diameter, td.radius());
        for (int c : td.center()) printf("%d ", c);
        printf("\n");
        for (ll e : td.ecc) printf("%lld ", e);
        printf("\n");
    }
}
