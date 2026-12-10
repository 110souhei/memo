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
#include "../../Graph/eulerian-trail.hpp"

// 出力: オイラー路があれば 1、なければ 0。返した路が正しいか (つながる、全辺を 1 回ずつ、start から始まる) を確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, directed, start;
        cin >> n >> m >> directed >> start;
        Graph<int> g(n);
        vector<P> es(m);
        rep(i, m) {
            cin >> es[i].first >> es[i].second;
            if (directed) g.add_d_edge(es[i].first, es[i].second);
            else g.add_edge(es[i].first, es[i].second);
        }
        auto [ok, tr] = eulerian_trail(g, directed, start);
        if (ok) {
            if ((int)tr.size() != m) puts("BAD length");
            if (m > 0 && start >= 0 && tr[0].from != start) puts("BAD start");
            vector<int> cnt(m, 0);
            rep(i, (int)tr.size()) {
                auto& e = tr[i];
                if (i + 1 < (int)tr.size() && e.to != tr[i + 1].from) puts("BAD chain");
                if (e.idx < 0 || e.idx >= m) { puts("BAD idx"); continue; }
                cnt[e.idx]++;
                auto [a, b] = es[e.idx];
                if (!((a == e.from && b == e.to) || (!directed && a == e.to && b == e.from))) puts("BAD edge");
            }
            rep(i, m) if (cnt[i] != 1) puts("BAD count");
        }
        printf("%d\n", ok ? 1 : 0);
    }
}
