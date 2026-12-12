// 使い方: gen <seed>
// 出力: T / 各ケース「N / w(i, j) (0 <= i < j <= N) を i ごとに 1 行」。w は Monge
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (r - l + 1)); }

vector<vector<ll>> gen_weight(int n) {
    vector<vector<ll>> w(n + 1, vector<ll>(n + 1, 0));
    int mode = rng() % 6;
    if (mode <= 1) {
        // 長さ 1, 2 の辺は任意。それより長い辺は、隣り合う 4 点の不等式の差 (非負) を決めると決まる
        ll a = mode == 0 ? 3 : rnd(1, 1000000000);
        ll q = rng() % 2 ? 3 : rnd(0, a);
        int dens = rng() % 5;
        for (int d = 1; d <= n; d++) for (int i = 0; i + d <= n; i++) {
            int j = i + d;
            if (d <= 2) w[i][j] = rnd(-a, a);
            else w[i][j] = w[i][j - 1] + w[i + 1][j] - w[i + 1][j - 1] + ((int)(rng() % 4) < dens ? rnd(0, q) : 0);
        }
    } else if (mode == 2) {
        // 凸関数 f(j - i)。傾きは負から正へ
        vector<ll> s(n + 1), f(n + 1);
        for (auto& x : s) x = rnd(-10, 10);
        sort(s.begin(), s.end());
        f[0] = rnd(-20, 20);
        for (int d = 1; d <= n; d++) f[d] = f[d - 1] + s[d];
        for (int i = 0; i <= n; i++) for (int j = i + 1; j <= n; j++) w[i][j] = f[j - i];
    } else if (mode == 3) {
        // 区間内の組の非負の重みの和 (2 次元の累積和) + 定数
        vector<vector<ll>> c(n, vector<ll>(n, 0));
        for (int p = 0; p < n; p++) for (int q = p; q < n; q++) c[p][q] = rnd(0, 4);
        ll base = rnd(-5, 30);
        for (int i = 0; i <= n; i++) for (int j = i + 1; j <= n; j++) {
            w[i][j] = base;
            for (int p = i; p < j; p++) for (int q = p; q < j; q++) w[i][j] += c[p][q];
        }
    } else if (mode == 4) {
        // 区間和の 2 乗 + 定数 (大きい値も)
        ll m = rng() % 2 ? 5 : 100000;
        vector<ll> s(n + 1, 0);
        for (int i = 0; i < n; i++) s[i + 1] = s[i] + rnd(0, m);
        ll base = rnd(0, m * m * 4);
        for (int i = 0; i <= n; i++) for (int j = i + 1; j <= n; j++) w[i][j] = (s[j] - s[i]) * (s[j] - s[i]) + base;
    } else {
        // 全部同じ値、または長さに比例 (同じ距離の路が多い)
        ll a = rnd(-2, 2), b = rnd(-2, 2);
        for (int i = 0; i <= n; i++) for (int j = i + 1; j <= n; j++) w[i][j] = a * (j - i) + b;
    }
    if (rng() % 3 == 0) {
        // 各頂点の値を足しても Monge のまま
        vector<ll> a(n + 1), b(n + 1);
        for (auto& x : a) x = rnd(-30, 30);
        for (auto& x : b) x = rnd(-30, 30);
        for (int i = 0; i <= n; i++) for (int j = i + 1; j <= n; j++) w[i][j] += a[i] + b[j];
    }
    // いちばん長い辺と長さ 1 の辺は、どれだけ増やしても Monge のまま
    if (rng() % 8 == 0) w[0][n] += rng() % 2 ? 1000000000000000000LL : rnd(0, 100);
    if (rng() % 8 == 0) for (int i = 0; i < n; i++) if (rng() % 2) w[i][i + 1] += rnd(0, 100);
    return w;
}

int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n = t < 4 ? t + 1 : t < 25 ? rnd(1, 12) : rnd(13, 40);
        auto w = gen_weight(n);
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) printf("%lld ", w[i][j]);
            puts("");
        }
    }
}
