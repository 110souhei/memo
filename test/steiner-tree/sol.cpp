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
#include "../../Graph/steiner-tree.hpp"

int n, m, k;
vector<array<ll, 3>> e;
vector<int> ts;

// 返した辺が実在し、need を全部つなぐ木で、重みの和が c になるか
template <typename T>
void check(const vector<Edge<T>>& es, const vector<int>& need, T c) {
    if (c == SteinerTree<T>::MAX) {
        if (!es.empty()) puts("BAD unreachable");
        return;
    }
    vector<int> comp(n);
    iota(comp.begin(), comp.end(), 0);
    ll sum = 0;
    for (auto& x : es) {
        if (x.idx < 0 || x.idx >= m) {
            puts("BAD idx");
            return;
        }
        auto [u, v, w] = e[x.idx];
        if (!((u == x.from && v == x.to) || (v == x.from && u == x.to)) || T(w) != x.cost) puts("BAD edge");
        int a = comp[u], b = comp[v];
        if (a == b) puts("BAD cycle");
        rep(i, n) if (comp[i] == a) comp[i] = b;
        sum += w;
    }
    if (T(sum) != c) puts("BAD sum");
    for (int v : need) if (comp[v] != comp[need[0]]) puts("BAD connectivity");
    if (need.empty() && !es.empty()) puts("BAD empty");
    for (auto& x : es) if (comp[x.to] != comp[need[0]]) puts("BAD component");
}

// {全部つなぐ, シュタイナー森, dp の表}
template <typename T>
vector<ll> solve() {
    Graph<T> g(n);
    for (auto [u, v, w] : e) g.add_edge(u, v, T(w));
    SteinerTree<T> st(g, ts);
    const T MAX = SteinerTree<T>::MAX;
    auto val = [&](T x) { return x == MAX ? -1LL : (ll)x; };

    check(st.tree(), ts, st.cost());
    vector<ll> res = {val(st.cost())};

    // ターミナル 2i と 2i+1 をつなぐシュタイナー森
    int h = k / 2;
    vector<T> f(1 << h, 0);
    for (int s = 1; s < 1 << h; s++) {
        int t = 0;
        rep(i, h) if (s >> i & 1) t |= 3 << (2 * i);
        f[s] = st.cost(t);
        for (int a = (s - 1) & s; a; a = (a - 1) & s) f[s] = min(f[s], f[a] + f[s ^ a]);
    }
    res.push_back(val(f.back()));

    rep(s, 1 << k) {
        vector<int> need;
        rep(i, k) if (s >> i & 1) need.push_back(ts[i]);
        check(st.tree(s), need, st.cost(s));
        need.push_back(0);
        rep(v, n) {
            res.push_back(val(st.dp[s][v]));
            if (st.dp[s][v] < st.cost(s)) puts("BAD cost");
            need.back() = v;
            check(st.tree(s, v), need, st.dp[s][v]);
        }
    }
    return res;
}

// 木の正しさと、T = int, double でも同じになることは中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        e.assign(m, {});
        for (auto& [u, v, w] : e) cin >> u >> v >> w;
        cin >> k;
        ts.assign(k, 0);
        for (int& x : ts) cin >> x;
        auto r = solve<ll>();
        if (solve<int>() != r) puts("BAD int");
        if (solve<double>() != r) puts("BAD double");
        for (ll x : r) printf("%lld ", x);
        puts("");
    }
}
