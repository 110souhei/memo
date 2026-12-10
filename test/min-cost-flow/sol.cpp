#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/min-cost-flow.hpp"

// slope の折れ線と、上限 L で流したときの {流量, コスト}。流し方が正しいかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t, L;
        cin >> n >> m >> s >> t >> L;
        MinCostFlow<int, ll> a(n), b(n);
        for (int i = 0; i < m; i++) {
            int u, v, c, w;
            cin >> u >> v >> c >> w;
            a.add_edge(u, v, c, w);
            b.add_edge(u, v, c, w);
        }
        for (auto [f, c] : a.slope(s, t)) printf("%d:%lld ", f, c);
        auto [f, c] = b.flow(s, t, L);
        printf("| %d %lld\n", f, c);
        vector<ll> net(n, 0);
        ll cc = 0;
        for (auto e : b.edges()) {
            if (e.flow < 0 || e.flow > e.cap) puts("BAD capacity");
            net[e.from] -= e.flow, net[e.to] += e.flow, cc += (ll)e.flow * e.cost;
        }
        for (int v = 0; v < n; v++) if (net[v] != (v == s ? -f : v == t ? f : 0)) puts("BAD conservation");
        if (cc != c) puts("BAD cost");
    }
}
