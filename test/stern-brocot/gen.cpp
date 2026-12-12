// 1 行 1 クエリ。先頭の数が種類
//   1 a b c d k     小さい分数 a/b, c/d の道・LCA・深さ k の祖先・区間
//   2 m (c n) * m   道から分数 (大きい値になりうる)
//   3 n x y         分子・分母が n 以下で x/y に近い分数
//   4 n x y type    二分探索 (type は判定の種類)
//   5 a b c d k n   大きい値。sol の中で性質だけを確かめる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }

pair<ll, ll> frac(ll mx) {
    ll a = rnd(1, mx), b = rnd(1, mx);
    int t = rnd(0, 9);
    if (t == 0) a = 1;
    if (t == 1) b = 1;
    if (t == 2) a = b;
    if (t == 3) a = max<ll>(1, b - rnd(0, 2));
    if (t == 4) b = max<ll>(1, a - rnd(0, 2));
    ll g = gcd(a, b);
    return {a / g, b / g};
}

// 桁数がばらつく値
ll wide() {
    ll mx = 1;
    for (int i = rnd(0, 18); i > 0; i--) mx *= 10;
    return rnd(1, mx);
}

int main(int argc, char** argv) {
    rng.seed(stoull(argv[1]));
    int T = 60;
    printf("%d\n", T);
    while (T--) {
        int t = rnd(1, 5);
        if (t == 1) {
            ll mx = rnd(0, 2) ? rnd(1, 12) : rnd(1, 300);
            auto [a, b] = frac(mx);
            auto [c, d] = frac(mx);
            printf("1 %lld %lld %lld %lld %lld\n", a, b, c, d, rnd(0, 3) ? rnd(0, 8) : rnd(0, mx));
        } else if (t == 2) {
            int total = rnd(0, 85), mx = rnd(0, 1) ? 2 : 30;
            vector<int> len;
            while (total > 0) {
                len.push_back(min<ll>(total, rnd(1, mx)));
                total -= len.back();
            }
            printf("2 %d", (int)len.size());
            int c = rnd(0, 1);
            for (int l : len) printf(" %c %d", "LR"[c ^= 1], l);
            puts("");
        } else if (t == 3 || t == 4) {
            ll n = rnd(0, 4) ? rnd(1, 50) : rnd(1, 3), x, y;
            int s = rnd(0, 3);
            if (s == 0) x = rnd(0, 60), y = rnd(1, 60);
            else if (s == 1) x = rnd(0, 3000), y = rnd(1, 3000);
            else if (s == 2) x = rnd(1, 1000000000000000000), y = rnd(1, 1000000000000000000);
            else x = wide(), y = wide();
            printf("%d %lld %lld %lld", t, n, x, y);
            if (t == 4) printf(" %lld", rnd(0, 9) ? rnd(0, 2) : rnd(3, 4));
            puts("");
        } else {
            ll a = wide(), b = wide(), c = wide(), d = wide();
            if (rnd(0, 1)) a = rnd(1, 1000000000000000000), b = rnd(1, 1000000000000000000);
            if (rnd(0, 2) == 0) {
                // a/b に近い分数 (深い LCA になる)
                c = a, d = b;
                (rnd(0, 1) ? c : d) -= rnd(0, 1);
                c = max(c, 1LL), d = max(d, 1LL);
            }
            if (rnd(0, 9) == 0) {
                // フィボナッチ数の比 (最も深い道)
                a = b = 1;
                for (int i = rnd(0, 85); i > 0; i--) swap(a, b), b += a;
            }
            ll g = gcd(a, b), h = gcd(c, d);
            printf("5 %lld %lld %lld %lld %lld %lld\n", a / g, b / g, c / h, d / h, rnd(0, 2) ? rnd(0, 60) : wide(), wide());
        }
    }
}
