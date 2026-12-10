#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/gaussian-elimination.hpp"

// テスト用の最小限の素体
template <int Q>
struct Fp {
    int v;
    Fp(ll x = 0) : v((int)((x % Q + Q) % Q)) {}
    Fp& operator+=(Fp o) { v = (v + o.v) % Q; return *this; }
    Fp& operator-=(Fp o) { v = (v - o.v + Q) % Q; return *this; }
    Fp& operator*=(Fp o) { v = (int)((ll)v * o.v % Q); return *this; }
    Fp& operator/=(Fp o) { return *this *= o.inv(); }
    Fp operator-() const { return Fp(-v); }
    friend Fp operator+(Fp a, Fp b) { return a += b; }
    friend Fp operator-(Fp a, Fp b) { return a -= b; }
    friend Fp operator*(Fp a, Fp b) { return a *= b; }
    friend Fp operator/(Fp a, Fp b) { return a /= b; }
    bool operator==(Fp o) const { return v == o.v; }
    Fp inv() const { Fp r = 1, b = *this; for (int e = Q - 2; e; e >>= 1, b *= b) if (e & 1) r *= b; return r; }
};

// 出力: [det mod p と整数としての det (double で計算)] rank | 逆行列 | 解けるか、解空間の次元
// 逆行列・解・基底は A に掛けて確かめ、合わなければ BAD を出す
template <int Q>
void solve(const vector<vector<int>>& ai, const vector<int>& bi) {
    using F = Fp<Q>;
    int h = ai.size(), w = ai[0].size();
    vector<vector<F>> a(h, vector<F>(w));
    vector<F> b(h);
    rep(i, h) { rep(j, w) a[i][j] = ai[i][j]; b[i] = bi[i]; }
    auto mul = [&](const vector<F>& x) { vector<F> y(h); rep(i, h) rep(j, w) y[i] += a[i][j] * x[j]; return y; };
    if (h == w) {
        vector<vector<double>> d(h, vector<double>(w));
        rep(i, h) rep(j, w) d[i][j] = ai[i][j];
        printf("%d %lld ", determinant(a).v, llround(determinant(d)));
        auto inv = matrix_inverse(a);
        if ((determinant(a) == F(0)) != inv.empty()) puts("BAD inverse existence");
        if (!inv.empty()) {
            rep(i, h) rep(j, h) {
                F s = 0;
                rep(k, h) s += a[i][k] * inv[k][j];
                if (!(s == F(i == j))) puts("BAD inverse");
            }
            if (matrix_inverse(inv) != a) puts("BAD inverse twice");
        }
    }
    int r = matrix_rank(a);
    printf("%d |", r);
    auto res = linear_equation(a, b);
    if (res.empty()) {
        printf(" no\n");
        return;
    }
    if (mul(res[0]) != b) puts("BAD solution");
    vector<F> zero(h);
    for (int k = 1; k < (int)res.size(); k++) if (mul(res[k]) != zero) puts("BAD kernel");
    vector<vector<F>> basis(res.begin() + 1, res.end());
    if (!basis.empty() && matrix_rank(basis) != (int)basis.size()) puts("BAD basis");
    printf(" yes %d\n", (int)res.size() - 1);
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int p, h, w;
        cin >> p >> h >> w;
        vector<vector<int>> a(h, vector<int>(w));
        vector<int> b(h);
        for (auto& row : a) for (auto& x : row) cin >> x;
        for (auto& x : b) cin >> x;
        if (p == 3) solve<3>(a, b);
        else solve<5>(a, b);
    }
}
