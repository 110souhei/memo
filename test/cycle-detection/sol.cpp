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
#include "../../Graph/cycle-detection.hpp"

// 出力: 閉路があれば 1、なければ 0。見つけた閉路が本当に閉路か (辺がつながる、同じ辺・同じ頂点を 2 度使わない) を確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, directed;
        cin >> n >> m >> directed;
        Graph<int> g(n);
        vector<P> es(m);
        rep(i, m) {
            cin >> es[i].first >> es[i].second;
            if (directed) g.add_d_edge(es[i].first, es[i].second);
            else g.add_edge(es[i].first, es[i].second);
        }
        auto c = cycle_detection(g, directed);
        set<int> ids, vs;
        rep(i, (int)c.size()) {
            auto& e = c[i];
            if (e.to != c[(i + 1) % c.size()].from) puts("BAD chain");
            if (e.idx < 0 || e.idx >= m || !ids.insert(e.idx).second) puts("BAD edge id");
            else {
                auto [a, b] = es[e.idx];
                if (!((a == e.from && b == e.to) || (!directed && a == e.to && b == e.from))) puts("BAD edge");
            }
            if (!vs.insert(e.from).second) puts("BAD vertex");
        }
        printf("%d\n", c.empty() ? 0 : 1);
    }
}
