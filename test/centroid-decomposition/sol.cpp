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
#include "../../Graph/centroid-decomposition.hpp"

// 出力: 距離 d (1 <= d < n) ごとの頂点の組の個数。
// 重心ごとに受け持ちの範囲を BFS し、重心を通る組を数える。範囲の大きさが半分以下に分かれているかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        rep(i, m) {
            int u, v;
            cin >> u >> v;
            g.add_edge(u, v);
        }
        CentroidDecomposition<int> cd(g);
        int lg = 0;
        while ((1 << (lg + 1)) <= n) lg++;
        vector<ll> ans(n, 0);
        vector<int> dist(n, -1);
        rep(c, n) {
            if (cd.dep[c] < 0 || cd.dep[c] > lg) puts("BAD dep");
            if (cd.par[c] >= 0 && cd.dep[cd.par[c]] + 1 != cd.dep[c]) puts("BAD par");
            vector<int> all = {c};
            vector<vector<int>> subs;
            dist[c] = 0;
            for (auto& e : g.g[c]) {
                int s = e.to;
                if (cd.dep[s] <= cd.dep[c]) continue;
                vector<int> q = {s};
                dist[s] = 1;
                for (int i = 0; i < (int)q.size(); i++) {
                    int v = q[i];
                    if (cd.dep[v] > cd.dep[c] && cd.par[v] >= 0 && cd.dep[cd.par[v]] < cd.dep[c]) puts("BAD par range");
                    for (auto& f : g.g[v]) if (dist[f.to] < 0 && cd.dep[f.to] > cd.dep[c]) dist[f.to] = dist[v] + 1, q.push_back(f.to);
                }
                subs.push_back(q);
                for (int v : q) all.push_back(v);
            }
            for (auto& q : subs) if ((int)q.size() * 2 > (int)all.size()) puts("BAD centroid");
            // 重心からの距離の度数で、重心を通る組を数える
            auto freq = [&](const vector<int>& vs) { vector<ll> f(n, 0); for (int v : vs) f[dist[v]]++; return f; };
            auto fa = freq(all);
            rep(a, n) rep(b, n) if (a + b < n && a + b > 0) ans[a + b] += fa[a] * fa[b];
            for (auto& q : subs) {
                auto fs = freq(q);
                rep(a, n) rep(b, n) if (a + b < n) ans[a + b] -= fs[a] * fs[b];
            }
            for (int v : all) dist[v] = -1;
        }
        for (int d = 1; d < n; d++) printf("%lld ", ans[d] / 2);
        printf("\n");
    }
}
