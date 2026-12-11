#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/link-cut-tree.hpp"

// 2 本を同じ操作で動かす
// 1 本目: 値 = 10 a + b の和 (可換)
// 2 本目: 値 = 一次関数 x -> a x + b (mod 998244353)。u から v へ順に合成する (可換でない)
// 出力: g は「1 本目 a b」、p は「和 合成の a 合成の b」、q と a は 2 本の答えを並べる
const ll MD = 998244353;
using F = pair<ll, ll>;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m, q;
        scanf("%d %d %d", &n, &m, &q);
        vector<ll> s(n);
        vector<F> f(n);
        rep(i, n) {
            scanf("%lld %lld", &f[i].first, &f[i].second);
            s[i] = 10 * f[i].first + f[i].second;
        }
        auto op1 = [](ll x, ll y) { return x + y; };
        LinkCutTree t1(s, op1, 0LL);
        // 先に x、後で y を当てる
        auto op2 = [](F x, F y) { return F(x.first * y.first % MD, (y.first * x.second + y.second) % MD); };
        LinkCutTree t2(f, op2, F(1, 0));
        rep(i, m) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (i % 2) swap(u, v);
            t1.link(u, v), t2.link(v, u);
        }
        while (q--) {
            char c;
            scanf(" %c", &c);
            if (c == 'l') {
                int u, v;
                scanf("%d %d", &u, &v);
                t1.link(u, v), t2.link(v, u);
            } else if (c == 'c') {
                int u, v;
                scanf("%d %d", &u, &v);
                t1.cut(u, v), t2.cut(v, u);
            } else if (c == 's') {
                int v, a, b;
                scanf("%d %d %d", &v, &a, &b);
                t1.set(v, 10 * a + b), t2.set(v, F(a, b));
            } else if (c == 'g') {
                int v;
                scanf("%d", &v);
                printf("%lld %lld %lld\n", t1.get(v), t2.get(v).first, t2.get(v).second);
            } else if (c == 'p') {
                int u, v;
                scanf("%d %d", &u, &v);
                F x = t2.prod(u, v);
                printf("%lld %lld %lld\n", t1.prod(u, v), x.first, x.second);
            } else if (c == 'q') {
                int u, v;
                scanf("%d %d", &u, &v);
                printf("%d %d\n", (int)t1.connected(u, v), (int)t2.connected(v, u));
            } else if (c == 'a') {
                int u, v, r;
                scanf("%d %d %d", &u, &v, &r);
                printf("%d %d\n", t1.lca(u, v, r), t2.lca(v, u, r));
            } else {
                int v;
                scanf("%d", &v);
                t1.evert(v), t2.evert(v);
            }
        }
    }
}
