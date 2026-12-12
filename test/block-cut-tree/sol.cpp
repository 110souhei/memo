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
#include "../../Graph/block-cut-tree.hpp"

// 連結成分の個数
int count_components(int n, const vector<P>& es) {
    vector<int> par(n);
    iota(par.begin(), par.end(), 0);
    auto find = [&](int x) {
        while (par[x] != x) x = par[x] = par[par[x]];
        return x;
    };
    int c = n;
    for (auto [u, v] : es) {
        u = find(u), v = find(v);
        if (u != v) par[u] = v, c--;
    }
    return c;
}

// 出力: 成分の個数 / 辺ごとの成分番号 (最初に現れた順に振り直す。自己ループは -1) / 関節点
// 頂点集合、Block-Cut Tree の形、関節点の列の整合性は中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        vector<P> es(m);
        for (auto& [u, v] : es) cin >> u >> v, g.add_edge(u, v);
        BlockCutTree<int> bct(g);
        int K = bct.size();
        if ((int)bct.comp_vertices.size() != K || (int)bct.comp_edges.size() != K || (int)bct.edge_comp.size() != m) puts("BAD size");

        // 辺の分け方
        vector<int> cnt(m, 0);
        rep(c, K) for (int id : bct.comp_edges[c]) {
            if (id < 0 || id >= m) { puts("BAD edge id"); continue; }
            cnt[id]++;
            if (bct.edge_comp[id] != c) puts("BAD edge_comp");
        }
        rep(i, m) {
            bool loop = es[i].first == es[i].second;
            if (cnt[i] != (loop ? 0 : 1)) puts("BAD edge count");
            if ((bct.edge_comp[i] < 0) != loop) puts("BAD loop");
        }

        // 頂点集合: 辺があれば辺の端点の集合、なければ自己ループ以外の辺を持たない 1 頂点
        vector<int> deg(n, 0), seen(n, 0);
        for (auto [u, v] : es) if (u != v) deg[u]++, deg[v]++;
        set<P> tedges;
        rep(c, K) {
            auto& cv = bct.comp_vertices[c];
            set<int> s(cv.begin(), cv.end());
            if (s.size() != cv.size()) puts("BAD dup vertex");
            if (bct.comp_edges[c].empty()) {
                if (cv.size() != 1 || deg[cv[0]] != 0) puts("BAD single");
            } else {
                set<int> t;
                for (int id : bct.comp_edges[c]) t.insert(es[id].first), t.insert(es[id].second);
                if (s != t) puts("BAD vertex set");
            }
            for (int v : cv) seen[v]++, tedges.insert({v, n + c});
        }
        rep(v, n) if (seen[v] == 0) puts("BAD unseen");

        // Block-Cut Tree: 元の頂点と、それを含む成分を結ぶ森。連結成分は元のグラフと同じ
        if ((int)bct.tree.g.size() != n + K) puts("BAD tree size");
        vector<P> tes;
        rep(x, n + K) for (auto& e : bct.tree.g[x]) {
            if (e.from != x) puts("BAD tree from");
            if (x < e.to) tes.emplace_back(x, e.to);
        }
        if (set<P>(tes.begin(), tes.end()) != tedges || tes.size() != tedges.size()) puts("BAD tree edges");
        if (count_components(n + K, tes) != n + K - (int)tes.size()) puts("BAD not forest");
        if (count_components(n + K, tes) != count_components(n, es)) puts("BAD tree components");

        // 関節点
        vector<int> art;
        rep(v, n) {
            if (bct.is_articulation(v) != (seen[v] >= 2)) puts("BAD is_articulation");
            if (seen[v] >= 2) art.push_back(v);
        }
        if (art != bct.articulation) puts("BAD articulation");

        vector<int> lab(K, -1);
        int k = 0;
        printf("%d\n", K);
        rep(i, m) {
            int c = bct.edge_comp[i];
            if (c >= 0 && lab[c] < 0) lab[c] = k++;
            printf("%d ", c < 0 ? -1 : lab[c]);
        }
        printf("\nA:");
        for (int v : bct.articulation) printf(" %d", v);
        printf("\n");
    }
}
