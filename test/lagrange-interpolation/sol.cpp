#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/lagrange-interpolation.hpp"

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

// 出力: 1 は f(x)、2 は係数 (低次から)、3 は和。2 は求めた多項式が全点を通るかを確かめ、だめなら BAD を出す
template <int Q>
void solve(int type) {
    using F = Fp<Q>;
    if (type == 1) {
        int m;
        ll x;
        cin >> m >> x;
        vector<F> y(m);
        rep(i, m) { ll v; cin >> v; y[i] = v; }
        printf("%d\n", lagrange_interpolation(y, x).v);
    } else if (type == 2) {
        int m;
        cin >> m;
        vector<F> x(m), y(m);
        rep(i, m) { ll v; cin >> v; x[i] = v; }
        rep(i, m) { ll v; cin >> v; y[i] = v; }
        auto c = polynomial_interpolation(x, y);
        if ((int)c.size() != m) puts("BAD size");
        rep(i, m) {
            F s = 0;
            for (int j = m - 1; j >= 0; j--) s = s * x[i] + c[j];
            if (!(s == y[i])) puts("BAD eval");
        }
        rep(i, m) printf("%d%c", c[i].v, i + 1 < m ? ' ' : '\n');
        if (m == 0) printf("\n");
    } else {
        ll n;
        int k;
        cin >> n >> k;
        printf("%d\n", sum_of_powers<F>(n, k).v);
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type;
        ll p;
        cin >> type >> p;
        if (p == 998244353) solve<998244353>(type);
        else solve<1000000007>(type);
    }
}
