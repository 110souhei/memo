// 使い方: gen <seed>
// 出力: T / 各ケース (p は 998244353 か 1000000007)
//   「1 p m x」の次の行に y_0 ... y_{m-1}: f(i) = y_i となる m - 1 次以下の f の f(x) (m = 0 もある)
//   「2 p m」の次の行に x_0 ... x_{m-1}、次の行に y_0 ... y_{m-1}: 相異なる点を通す多項式の係数
//   「3 p n k」: Σ_{i<n} i^k
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); }

// 値の列: ランダム、全部同じ、全部 0、低次の多項式の値
vector<ll> values(int m, ll p, const vector<ll>& xs) {
    vector<ll> y(m);
    int t = rnd(0, 5);
    if (t == 0) { ll c = rnd(0, p - 1); for (auto& v : y) v = c; }
    else if (t == 1) { for (auto& v : y) v = 0; }
    else if (t == 2) {
        int d = rnd(0, max(0, m - 2));
        vector<ll> c(d + 1);
        for (auto& v : c) v = rnd(-5, 5);
        for (int i = 0; i < m; i++) {
            ll s = 0, x = ((xs[i] % p) + p) % p;
            for (int j = d; j >= 0; j--) s = ((__int128)s * x + c[j] + p) % p;
            y[i] = s;
        }
    } else {
        for (auto& v : y) v = rnd(0, p - 1);
    }
    return y;
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        ll p = rnd(0, 2) ? 998244353 : 1000000007;
        int type = rnd(1, 3);
        if (type == 1) {
            int m = rnd(0, 3) ? rnd(0, 40) : rnd(0, 2);
            ll x;
            int t = rnd(0, 6);
            if (t == 0) x = rnd(0, max(0, m - 1));
            else if (t == 1) x = rnd(-50, 100);
            else if (t == 2) x = rnd(0, (ll)1e18);
            else if (t == 3) x = rnd((ll)-1e18, 0);
            else if (t == 4) x = p * rnd(1, 3) + rnd(-3, m + 3);  // x mod p が点の近く
            else if (t == 5) x = rnd(0, 1) ? -1 : m;
            else x = (ll)1e18 - rnd(0, 5);
            vector<ll> xs(m);
            iota(xs.begin(), xs.end(), 0);
            auto y = values(m, p, xs);
            printf("1 %lld %d %lld\n", p, m, x);
            for (int i = 0; i < m; i++) printf("%lld%c", y[i], i + 1 < m ? ' ' : '\n');
            if (m == 0) printf("\n");
        } else if (type == 2) {
            int m = rnd(0, 3) ? rnd(0, 30) : rnd(0, 2);
            vector<ll> xs;
            int t = rnd(0, 2);
            if (t == 0) {
                // 0, ..., m-1 を並べ替え
                xs.resize(m);
                iota(xs.begin(), xs.end(), 0);
                shuffle(xs.begin(), xs.end(), rng);
            } else {
                // 小さい範囲 (負を含む) か mod 全体から相異なる値
                set<ll> s;
                while ((int)s.size() < m) s.insert(t == 1 ? rnd(-40, 40) : rnd(0, p - 1));
                xs.assign(s.begin(), s.end());
                shuffle(xs.begin(), xs.end(), rng);
            }
            auto y = values(m, p, xs);
            printf("2 %lld %d\n", p, m);
            for (int i = 0; i < m; i++) printf("%lld%c", xs[i], i + 1 < m ? ' ' : '\n');
            if (m == 0) printf("\n");
            for (int i = 0; i < m; i++) printf("%lld%c", y[i], i + 1 < m ? ' ' : '\n');
            if (m == 0) printf("\n");
        } else {
            ll n;
            int k;
            int t = rnd(0, 4);
            if (t == 0) n = rnd(0, 300), k = rnd(0, 40);
            else if (t == 1) n = rnd(0, 3000), k = rnd(0, 300);
            else if (t == 2) k = rnd(0, 20), n = rnd(0, k + 3);  // 補間せず表から返る範囲とその境目
            else if (t == 3) n = rnd(0, 2), k = rnd(0, 3);
            else n = rnd(0, 1) ? rnd(0, (ll)1e18) : p * rnd(1, 3) + rnd(-3, 3), k = rnd(0, 3);  // 大きい n は閉じた式で比べる
            printf("3 %lld %lld %d\n", p, n, k);
        }
    }
}
