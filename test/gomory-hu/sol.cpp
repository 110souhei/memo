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
#include "../../Graph/gomory-hu.hpp"

// par が頂点 0 を根とする木か、辺 (v, par[v]) を切ったときの分け方のカットの値が weight[v] か、
// min_cut(u, v) が par をたどって求めた道の最小の辺と等しいかを確かめる
template <typename T>
string check(int n, const vector<tuple<int, int, ll>>& es, const GomoryHu<T>& gh) {
    if ((int)gh.par.size() != n || (int)gh.weight.size() != n) return "BAD size";
    if (n == 0) return "";
    if (gh.par[0] != -1 || gh.weight[0] != 0) return "BAD root";
    vector<vector<int>> anc(n);   // v から根までの頂点の列
    rep(v, n) {
        int u = v;
        while (u != -1) {
            if (u < 0 || u >= n || (int)anc[v].size() > n) return "BAD tree";
            anc[v].push_back(u);
            u = gh.par[u];
        }
        if (anc[v].back() != 0) return "BAD tree";
    }
    auto in_subtree = [&](int v, int r) { return find(anc[v].begin(), anc[v].end(), r) != anc[v].end(); };
    for (int r = 1; r < n; r++) {
        ll cut = 0;
        for (auto [u, v, w] : es) {
            if (in_subtree(u, r) != in_subtree(v, r)) cut += w;
        }
        if (cut != gh.weight[r]) return "BAD cut";
    }
    rep(u, n) rep(v, n) {
        if (u == v) continue;
        ll mn = LLONG_MAX;
        for (int x : anc[u]) if (!in_subtree(v, x)) mn = min(mn, (ll)gh.weight[x]);
        for (int x : anc[v]) if (!in_subtree(u, x)) mn = min(mn, (ll)gh.weight[x]);
        if (gh.min_cut(u, v) != mn) return "BAD min_cut";
    }
    return "";
}

// 出力: 全頂点対 u < v の最小カット。重みの和の 2 倍が int に収まるときは Graph<int> 版も確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<ll> g(n);
        vector<tuple<int, int, ll>> es(m);
        ll sum = 0;
        for (auto& [u, v, w] : es) {
            cin >> u >> v >> w;
            g.add_edge(u, v, w);
            sum += w;
        }
        GomoryHu<ll> gh(g);
        string msg = check(n, es, gh);
        if (msg != "") puts(msg.c_str());
        if (sum * 2 <= INT_MAX) {
            Graph<int> gi(n);
            for (auto [u, v, w] : es) gi.add_edge(u, v, (int)w);
            GomoryHu ghi(gi);
            msg = check(n, es, ghi);
            if (msg != "") printf("%s (int)\n", msg.c_str());
            rep(u, n) rep(v, n) {
                if (u != v && ghi.min_cut(u, v) != gh.min_cut(u, v)) puts("BAD int");
            }
        }
        rep(u, n) {
            for (int v = u + 1; v < n; v++) printf("%lld ", gh.min_cut(u, v));
        }
        puts("");
    }
}
