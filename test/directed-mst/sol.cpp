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
#include "../../Graph/directed-mst.hpp"

struct E {
    int u, v;
    ll c;
};

// コストの和 (なければ "none") を返す。辺が実在して全域有向木になっているかも確かめる
template <typename T>
string solve(int n, int r, const vector<E>& es) {
    Graph<T> g(n);
    for (auto& e : es) g.add_d_edge(e.u, e.v, (T)e.c);
    auto [cost, in] = directed_mst(g, r);
    if (in.empty()) return "none";
    if ((int)in.size() != n) return "BAD size";
    if (in[r].idx != -1 || in[r].from != -1 || in[r].to != r || in[r].cost != 0) return "BAD root";
    ll sum = 0;
    rep(v, n) {
        if (v == r) continue;
        auto& e = in[v];
        if (e.idx < 0 || e.idx >= (int)es.size()) return "BAD idx";
        auto& f = es[e.idx];
        if (e.from != f.u || e.to != f.v || (ll)e.cost != f.c || e.to != v) return "BAD edge";
        sum += f.c;
        int x = v;
        for (int k = 0; k < n && x != r; k++) x = in[x].from;
        if (x != r) return "BAD tree";
    }
    if (cost != sum) return "BAD cost";
    return to_string(sum);
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, r;
        cin >> n >> m >> r;
        vector<E> es(m);
        for (auto& e : es) cin >> e.u >> e.v >> e.c;
        string a = solve<int>(n, r, es);
        if (solve<ll>(n, r, es) != a) puts("BAD ll");
        if (solve<double>(n, r, es) != a) puts("BAD double");
        puts(a.c_str());
    }
}
