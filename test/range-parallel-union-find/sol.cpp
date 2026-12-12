#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);
#include "../../DataStructure/range-parallel-union-find.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, q;
        scanf("%d %d", &n, &q);
        vector<ll> x(n);
        rep(i, n) scanf("%lld", &x[i]);
        RangeParallelUnionFind uf(n), plain(n);
        vector<int> sz(n, 1);
        ll ans = 0;
        rep(i, q) {
            int k, a, b;
            scanf("%d %d %d", &k, &a, &b);
            int before = uf.count(), called = 0;
            int res = uf.unite(a, b, k, [&](int u, int v) {
                // sz は併合前の代表だけが正の値を持つ
                if (u == v || !sz[u] || !sz[v]) puts("BAD callback");
                if (uf.leader(u) != u || uf.leader(v) != u) puts("BAD leader");
                sz[u] += sz[v], sz[v] = 0;
                if (uf.size(u) != sz[u]) puts("BAD size");
                ans = (ans + x[u] * x[v]) % mod;
                x[u] = (x[u] + x[v]) % mod;
                called++;
            });
            if (res != called || uf.count() != before - res) puts("BAD count");
            if (plain.unite(a, b, k) != res) puts("BAD plain");
            printf("%lld %d %d\n", ans, res, uf.count());
        }
        rep(i, n) {
            int m = 0;
            while (!uf.same(m, i)) m++;
            if (!plain.same(m, i) || plain.size(i) != uf.size(i)) puts("BAD plain");
            printf("%d %d %lld\n", m, uf.size(i), x[uf.leader(i)]);
        }
    }
}
