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
#include "../../Graph/k-shortest-walk.hpp"

// 出力: 求まった個数と長さの列。重みが int に収まるときは Graph<int> と Graph<ll> の結果が同じことも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, N, M, s, t, K;
        cin >> type >> N >> M >> s >> t >> K;
        Graph<ll> g(N);
        Graph<int> gi(N);
        bool small = true;
        rep(i, M) {
            int u, v;
            ll c;
            cin >> u >> v >> c;
            if (c > INT_MAX) small = false;
            if (type) g.add_edge(u, v, c), gi.add_edge(u, v, c);
            else g.add_d_edge(u, v, c), gi.add_d_edge(u, v, c);
        }
        auto res = k_shortest_walk(g, s, t, K);
        if (small && k_shortest_walk(gi, s, t, K) != res) puts("BAD int");
        printf("%d", (int)res.size());
        for (ll x : res) printf(" %lld", x);
        puts("");
    }
}
