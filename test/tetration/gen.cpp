// 使い方: gen <seed>
// 出力: T / 各ケース「0 a b m」(a を b 段重ねた塔) または「1 n m / a_1 ... a_n」(値の違う塔)
// m > 3000 のケースでは、愚直解で計算できるように 3 段目から上の実際の値を 10^4 以下にする
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }

ll small_mod() {
    int t = rng() % 5;
    if (t == 0) return rnd(1, 20);
    if (t == 1) return 1LL << rnd(0, 11);
    if (t == 2) {   // 小さい素因数だけの m
        ll m = 1;
        while (true) {
            ll p = vector<ll>{2, 2, 3, 3, 5, 7}[rng() % 6];
            if (m * p > 3000) return m;
            m *= p;
            if (rng() % 8 == 0) return m;
        }
    }
    return t == 3 ? rnd(1, 300) : rnd(1, 3000);
}

// φ の試し割りが軽く済む大きい m
ll big_mod() {
    int t = rng() % 5;
    if (t == 0) return vector<ll>{998244353, 1000000007, 1000000000, 999999999}[rng() % 4];
    if (t == 1) return rnd(3001, 1000000000);
    if (t == 2) return 1LL << rnd(12, 62);
    if (t == 3) return vector<ll>{1000000000000000000LL, 4052555153018976267LL, 614889782588491410LL}[rng() % 3];   // 10^18, 3^39, 47 以下の素数の積
    return rnd(1000, 1000000) * rnd(1000, 1000000) * rnd(1000, 1000000);
}

ll value() {
    int t = rng() % 10;
    if (t == 0) return 0;
    if (t == 1) return 1;
    if (t <= 5) return rnd(2, 4);
    if (t <= 7) return rnd(0, 30);
    return t == 8 ? rnd(0, 1000000000) : rnd(0, 1000000000000000000LL);
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 100;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 8;
        if (type <= 2) {
            ll b = rng() % 4 ? rnd(0, 8) : rng() % 2 ? rnd(0, 200) : rnd(0, 1000000000000000000LL);
            printf("0 %lld %lld %lld\n", value(), b, small_mod());
        } else if (type == 3) {
            printf("0 %lld %lld %lld\n", rnd(0, 10000), rnd(0, 3), big_mod());
        } else if (type <= 6) {
            int n = rng() % 10 ? rnd(0, 7) : rnd(50, 150);
            bool big = rng() % 2;   // 0 と 1 を減らして高い塔にする
            printf("1 %d %lld\n", n, small_mod());
            for (int i = 0; i < n; i++) {
                ll x = value();
                if (big && x <= 1 && rng() % 10) x = rnd(2, 10);
                printf("%lld ", x);
            }
            puts("");
        } else {
            int n = rnd(0, 4);
            vector<ll> a;
            for (int i = 0; i < n; i++) a.push_back(i < 2 ? (rng() % 2 ? value() : rnd(0, 1000000000000000000LL)) : i == 2 ? rnd(0, 13) : rnd(0, 3));
            printf("1 %d %lld\n", n, big_mod());
            for (ll x : a) printf("%lld ", x);
            puts("");
        }
    }
}
