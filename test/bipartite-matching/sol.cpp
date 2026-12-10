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
#include "../../Graph/bipartite-matching.hpp"

// 出力: 最大マッチングの大きさ / Graph 版の大きさ (二部グラフでなければ -1)
// マッチングと頂点被覆の正しさは中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, E;
        cin >> n >> m >> E;
        BipartiteMatching bm(n, m);
        set<P> es;
        rep(i, E) {
            int l, r;
            cin >> l >> r;
            bm.add_edge(l, r);
            es.insert({l, r});
        }
        int k = bm.max_matching();
        if (bm.max_matching() != k) puts("BAD twice");
        auto mt = bm.matching();
        if ((int)mt.size() != k) puts("BAD size");
        set<int> ul, ur;
        for (auto [l, r] : mt) if (!es.count({l, r}) || !ul.insert(l).second || !ur.insert(r).second) puts("BAD matching");
        auto [cl, cr] = bm.min_vertex_cover();
        if ((int)(cl.size() + cr.size()) != k) puts("BAD cover size");
        set<int> sl(cl.begin(), cl.end()), sr(cr.begin(), cr.end());
        for (auto [l, r] : es) if (!sl.count(l) && !sr.count(r)) puts("BAD cover");
        printf("%d\n", k);

        int N, M;
        cin >> N >> M;
        Graph<int> g(N);
        vector<P> ge(M);
        rep(i, M) cin >> ge[i].first >> ge[i].second, g.add_edge(ge[i].first, ge[i].second);
        auto mate = bipartite_matching(g);
        if (mate.empty()) {
            printf("-1\n");
            continue;
        }
        int c = 0;
        rep(v, N) if (mate[v] >= 0) {
            c++;
            if (mate[mate[v]] != v) puts("BAD mate");
            bool ok = false;
            for (auto [a, b] : ge) if ((a == v && b == mate[v]) || (b == v && a == mate[v])) ok = true;
            if (!ok) puts("BAD mate edge");
        }
        printf("%d\n", c / 2);
    }
}
