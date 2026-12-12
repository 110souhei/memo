#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/primitive-root.hpp"

// 原始根と位数を求め、性質を確かめる。
// p < 3000: 「最小の原始根 位数」を出す (原始根は x^d を順に計算して位数が p - 1 かを確かめる)
// 大きい p: 入力の p - 1 の素因数分解で原始根・最小性・位数を確かめ、「big ok」を出す
typedef unsigned long long ull;

ull mulm(ull a, ull b, ull m) { return (unsigned __int128)a * b % m; }
ull powm(ull a, ull e, ull m) {
    ull r = 1 % m;
    for (a %= m; e; e >>= 1, a = mulm(a, a, m)) if (e & 1) r = mulm(r, a, m);
    return r;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        ll p, x;
        int k;
        scanf("%lld %lld %d", &p, &x, &k);
        vector<pair<ull, int>> fs(k);
        for (auto& [q, e] : fs) scanf("%llu %d", &q, &e);

        PrimitiveRoot pr(p);
        ll g = primitive_root(p), o = multiplicative_order(x, p);
        if (pr.fs != fs) puts("BAD factorization");
        if (pr.root() != g || pr.order(x) != o) puts("BAD struct");
        if (g < 1 || g >= p) {
            printf("BAD range %lld\n", g);
            continue;
        }
        ull P = p, xa = ((x % p) + p) % p;
        if (p < 3000) {
            ll d = 1, cur = g;
            while (cur != 1) cur = cur * g % p, d++;
            if (d != p - 1) printf("BAD not primitive %lld\n", g);
            if (!pr.is_primitive_root(g) || (p > 2 && pr.is_primitive_root(1))) puts("BAD is_primitive_root");
            printf("%lld %lld\n", g, o);
            continue;
        }
        auto is_root = [&](ull h) {
            if (powm(h, P - 1, P) != 1) return false;
            for (auto [q, e] : fs) if (powm(h, (P - 1) / q, P) == 1) return false;
            return true;
        };
        bool ok = is_root(g);
        for (ull h = 1; h < (ull)g; h++) if (is_root(h)) ok = false;  // より小さい原始根はない
        // o は位数: o | p - 1、x^o = 1、o の素因数 q で x^(o/q) != 1
        ok &= o >= 1 && (P - 1) % o == 0 && powm(xa, o, P) == 1;
        if (ok) for (auto [q, e] : fs) if (o % q == 0 && powm(xa, o / q, P) == 1) ok = false;
        puts(ok ? "big ok" : "BAD big");
    }
}
