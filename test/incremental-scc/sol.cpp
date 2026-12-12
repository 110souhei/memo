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
#include "../../Graph/incremental-scc.hpp"

// 出力: 各ケース 2 行「辺ごとの時刻 (なければ M)」「各時刻の X = Σ_{i<j, 同じ成分} x_i x_j mod 998244353」
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<ll> x(n);
        rep(i, n) scanf("%lld", &x[i]);
        vector<pair<int, int>> es(m);
        Graph<int> g(n);
        for (auto& [a, b] : es) {
            scanf("%d %d", &a, &b);
            g.add_d_edge(a, b);
        }
        vector<int> t = incremental_scc(n, es);
        if (incremental_scc(g) != t) puts("BAD graph version");
        rep(i, m) if (t[i] < i || t[i] > m) puts("BAD range");
        // 時刻ごとに併合して、成分の重みの和を持つ
        vector<vector<int>> at(m + 1);
        rep(i, m) at[t[i]].push_back(i);
        vector<int> par(n);
        iota(par.begin(), par.end(), 0);
        auto root = [&](int v) {
            while (par[v] != v) v = par[v] = par[par[v]];
            return v;
        };
        vector<ll> sum = x;
        ll X = 0;
        vector<ll> out(m);
        rep(i, m) {
            for (int e : at[i]) {
                int a = root(es[e].first), b = root(es[e].second);
                if (a == b) continue;
                X = (X + sum[a] * sum[b]) % mod;
                par[b] = a;
                sum[a] = (sum[a] + sum[b]) % mod;
            }
            out[i] = X;
        }
        rep(i, m) printf("%d%c", t[i], i + 1 < m ? ' ' : '\n');
        if (m == 0) puts("");
        rep(i, m) printf("%lld%c", out[i], i + 1 < m ? ' ' : '\n');
        if (m == 0) puts("");
    }
}
