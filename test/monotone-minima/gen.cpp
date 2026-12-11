// 使い方: gen <seed>
// 出力: T / 各ケース「h w / 行列 h 行 w 列 / n / c(i, j) (0 <= i < j <= n) を i ごとに 1 行」
// 前半は各行の最小値 (最も左) の列が単調非減少な行列、後半は Monge なコスト
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (r - l + 1)); }

// 各行の最小値の列が単調な h × w 行列
vector<vector<ll>> gen_matrix(int h, int w) {
    vector<vector<ll>> a(h, vector<ll>(w));
    int mode = rng() % 4;
    if (mode == 0) {
        // 最小値の位置を単調に選び、左は真に大きく、右は以上 (同じ値もあり)
        vector<int> p(h);
        for (auto& x : p) x = rng() % w;
        sort(p.begin(), p.end());
        for (int i = 0; i < h; i++) {
            ll mn = rnd(-5, 5);
            for (int j = 0; j < w; j++) a[i][j] = j < p[i] ? mn + rnd(1, 4) : j == p[i] ? mn : mn + rnd(0, 3);
        }
    } else if (mode == 1) {
        // Monge: a_i + b_j + Σ_{p > i, q < j} wt(p, q) (wt >= 0)
        vector<vector<ll>> wt(h + 1, vector<ll>(w + 1, 0));
        int dens = rng() % 4;
        for (int p = 0; p < h; p++) for (int q = 0; q < w; q++) if ((int)(rng() % 4) < dens) wt[p][q] = rnd(0, 3);
        vector<ll> ra(h), rb(w);
        for (auto& x : ra) x = rnd(-20, 20);
        for (auto& x : rb) x = rnd(-6, 6);
        for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) {
            ll s = ra[i] + rb[j];
            for (int p = i + 1; p < h; p++) for (int q = 0; q < j; q++) s += wt[p][q];
            a[i][j] = s;
        }
    } else if (mode == 2) {
        ll v = rnd(-3, 3);
        for (auto& r : a) for (auto& x : r) x = v;
    } else {
        // 凸関数 g で g(j - x_i) (x_i は単調)。大きい値
        vector<ll> x(h);
        for (auto& v : x) v = rnd(-3, w + 3);
        sort(x.begin(), x.end());
        ll c = rnd(0, 1000000);
        for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) a[i][j] = c * (j - x[i]) * (j - x[i]) + (ll)1e12;
    }
    return a;
}

// Monge なコスト c(i, j) (0 <= i < j <= n)
vector<vector<ll>> gen_cost(int n) {
    vector<vector<ll>> c(n + 1, vector<ll>(n + 1, 0));
    int mode = rng() % 6;
    vector<ll> ra(n + 1, 0), rb(n + 1, 0);
    if (rng() % 2) {
        for (auto& x : ra) x = rnd(-30, 30);
        for (auto& x : rb) x = rnd(-30, 30);
    }
    if (mode == 0) {
        // 凸関数 g で g(j - i)
        vector<ll> g(n + 1);
        g[0] = 0;
        ll d = rnd(-40, 10);
        g[1] = rnd(-30, 30);
        for (int k = 2; k <= n; k++) d += rnd(0, 12), g[k] = g[k - 1] + d;
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) c[i][j] = g[j - i] + ra[i] + rb[j];
    } else if (mode == 1) {
        // (S_j - S_i)^2 + C (S は単調。区間和の 2 乗)
        vector<ll> s(n + 1, 0);
        ll mx = rng() % 3 == 0 ? 1000000 : 10;
        for (int k = 1; k <= n; k++) s[k] = s[k - 1] + rnd(0, mx);
        ll C = rng() % 2 ? rnd(0, mx * mx) : rnd(0, 20);
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) c[i][j] = (s[j] - s[i]) * (s[j] - s[i]) + C;
    } else if (mode == 2) {
        // 一般の Monge: a_i + b_j + Σ_{i <= p < q < j} wt(p, q) (wt >= 0)
        vector<vector<ll>> wt(n + 1, vector<ll>(n + 1, 0));
        int dens = 1 + rng() % 4;
        for (int p = 0; p < n; p++) for (int q = p + 1; q < n; q++) if ((int)(rng() % 4) < dens) wt[p][q] = rnd(0, 5);
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) {
            ll s = ra[i] + rb[j] - 10;
            for (int p = i; p < j; p++) for (int q = p + 1; q < j; q++) s += wt[p][q];
            c[i][j] = s;
        }
    } else if (mode == 3) {
        // 定数 (どの路も辺の数だけで決まる)
        ll v = rnd(-5, 5);
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) c[i][j] = v;
    } else if (mode == 4) {
        // 1 次関数 α(j - i) + β (+ a_i + b_j)。同じコストの路が多い
        ll al = rnd(-5, 5), be = rnd(-5, 5);
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) c[i][j] = al * (j - i) + be + ra[i] + rb[j];
    } else {
        // 凸関数 g(d) = m |d - L| + b で g(j - i)
        ll L = rnd(0, n), m = rnd(1, 4), b = rnd(-10, 10);
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) c[i][j] = m * llabs(j - i - L) + b;
    }
    return c;
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        bool big = rng() % 5 == 0;
        int h = rng() % 6 == 0 ? 0 : rnd(1, big ? 40 : 8), w = rnd(1, big ? 40 : 8);
        if (rng() % 8 == 0) h = 1;
        if (rng() % 8 == 0) w = 1;
        auto a = gen_matrix(h, w);
        printf("%d %d\n", h, w);
        for (auto& r : a) {
            for (int j = 0; j < w; j++) printf("%lld%c", r[j], j + 1 == w ? '\n' : ' ');
        }
        int n = rng() % 8 == 0 ? rnd(0, 1) : rnd(2, big ? 60 : 9);
        auto c = gen_cost(n);
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) printf("%lld%c", c[i][j], j == n ? '\n' : ' ');
        }
    }
}
