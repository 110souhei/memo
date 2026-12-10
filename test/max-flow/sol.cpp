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
#include "../../Graph/max-flow.hpp"

// 出力: flow(s, t, L) の値と、そのあと続けて flow(s, t) した合計
// 流し方 (edges) と min_cut が正しいかはここで確かめ、おかしければ BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t;
        ll L;
        cin >> n >> m >> s >> t >> L;
        MaxFlow<ll> mf(n);
        vector<array<ll, 3>> es(m);
        for (int i = 0; i < m; i++) {
            cin >> es[i][0] >> es[i][1] >> es[i][2];
            int id = mf.add_edge(es[i][0], es[i][1], es[i][2]);
            if (id != i) puts("BAD id");
        }
        ll f1 = mf.flow(s, t, L);
        ll f2 = mf.flow(s, t);
        printf("%lld %lld\n", f1, f1 + f2);

        // Graph<T> から作っても同じ値になる
        Graph<ll> G(n);
        for (auto& e : es) G.add_d_edge(e[0], e[1], e[2]);
        MaxFlow<ll> mg(G);
        if (mg.flow(s, t) != f1 + f2) puts("BAD from Graph");

        // 流量保存と容量制約
        vector<ll> net(n, 0);
        auto ed = mf.edges();
        for (int i = 0; i < m; i++) {
            auto e = ed[i];
            if (e.from != es[i][0] || e.to != es[i][1] || e.cap != es[i][2]) puts("BAD edge info");
            if (e.flow < 0 || e.flow > e.cap) puts("BAD capacity");
            net[e.from] -= e.flow, net[e.to] += e.flow;
        }
        for (int v = 0; v < n; v++) {
            ll want = v == s ? -(f1 + f2) : v == t ? f1 + f2 : 0;
            if (net[v] != want) puts("BAD conservation");
        }

        // 最小カット: s 側から t 側へ出る辺の容量の和が最大流と一致する
        auto cut = mf.min_cut(s);
        if (!cut[s] || cut[t]) puts("BAD cut side");
        ll c = 0;
        for (auto& e : es) if (cut[e[0]] && !cut[e[1]]) c += e[2];
        if (c != f1 + f2) puts("BAD cut value");
    }
}
