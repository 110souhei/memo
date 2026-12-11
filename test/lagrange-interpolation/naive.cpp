// 愚直解
//   1: 差分表から Newton の前進差分公式 f(x) = Σ_j C(x, j) Δ^j y_0
//   2: Vandermonde 行列の連立方程式を掃き出し法で解く
//   3: n が小さければ直接足す。大きい n (k <= 3) は閉じた式
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll p;
ll md(ll a) { return (a % p + p) % p; }
ll mul(ll a, ll b) { return (__int128)a * b % p; }
ll pw(ll a, ll e) { ll r = 1; a = md(a); for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a); return r; }
ll inv(ll a) { return pw(a, p - 2); }

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type;
        cin >> type >> p;
        if (type == 1) {
            int m;
            ll x;
            cin >> m >> x;
            vector<ll> d(m);
            for (auto& v : d) cin >> v;
            ll res = 0, c = 1;  // c = C(x, j)
            for (int j = 0; j < m; j++) {
                res = md(res + mul(c, d[0]));
                for (int i = 0; i + 1 < (int)d.size(); i++) d[i] = md(d[i + 1] - d[i]);
                d.pop_back();
                c = mul(mul(c, md(x - j)), inv(j + 1));
            }
            printf("%lld\n", res);
        } else if (type == 2) {
            int m;
            cin >> m;
            vector<ll> x(m), y(m);
            for (auto& v : x) cin >> v, v = md(v);
            for (auto& v : y) cin >> v;
            // a[i] = [1, x_i, x_i^2, ..., x_i^{m-1} | y_i]
            vector<vector<ll>> a(m, vector<ll>(m + 1));
            for (int i = 0; i < m; i++) {
                ll e = 1;
                for (int j = 0; j < m; j++) a[i][j] = e, e = mul(e, x[i]);
                a[i][m] = y[i];
            }
            for (int c = 0; c < m; c++) {
                int r = c;
                while (a[r][c] == 0) r++;
                swap(a[r], a[c]);
                ll iv = inv(a[c][c]);
                for (int j = 0; j <= m; j++) a[c][j] = mul(a[c][j], iv);
                for (int i = 0; i < m; i++) {
                    if (i == c || a[i][c] == 0) continue;
                    ll f = a[i][c];
                    for (int j = 0; j <= m; j++) a[i][j] = md(a[i][j] - mul(f, a[c][j]));
                }
            }
            for (int i = 0; i < m; i++) printf("%lld%c", a[i][m], i + 1 < m ? ' ' : '\n');
            if (m == 0) printf("\n");
        } else {
            ll n;
            int k;
            cin >> n >> k;
            ll res = 0;
            if (n <= 100000) {
                for (ll i = 0; i < n; i++) res = md(res + pw(i, k));
            } else {
                ll a = md(n), b = md(n - 1), s1 = mul(mul(a, b), inv(2));
                if (k == 0) res = a;
                else if (k == 1) res = s1;
                else if (k == 2) res = mul(mul(mul(b, a), md(2 * a - 1)), inv(6));
                else res = mul(s1, s1);
            }
            printf("%lld\n", res);
        }
    }
}
