// パスカルの三角形と定義どおりの積で計算する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Naive {
    ll p;
    vector<vector<ll>> c;
    explicit Naive(ll p) : p(p), c(700, vector<ll>(700, 0)) {
        for (int i = 0; i < 700; i++) {
            c[i][0] = 1;
            for (int j = 1; j <= i; j++) c[i][j] = (c[i - 1][j - 1] + (j < i ? c[i - 1][j] : 0)) % p;
        }
    }
    ll C(int n, int k) { return (n < 0 || k < 0 || k > n) ? 0 : c[n][k]; }
    ll P(int n, int k) {
        if (n < 0 || k < 0 || k > n) return 0;
        ll r = 1;
        for (int i = 0; i < k; i++) r = r * (n - i) % p;
        return r;
    }
    ll H(int n, int k) {
        if (n == 0 && k == 0) return 1;
        if (n <= 0 || k < 0) return 0;
        return C(n + k - 1, k);
    }
    ll cat(int n) { return n < 0 ? 0 : (C(2 * n, n) - C(2 * n, n + 1) + p) % p; }
    ll inv(ll n) {
        ll r = 1, a = n % p, e = p - 2;
        for (; e; e >>= 1, a = a * a % p) if (e & 1) r = r * a % p;
        return r;
    }
    void run(int n, int k) { printf("%lld %lld %lld %lld %lld ", C(n, k), P(n, k), H(n, k), cat(n), n >= 1 ? inv(n) : -1LL); }
};

int main() {
    int q;
    cin >> q;
    Naive a(998244353), b(1000000007);
    while (q--) {
        int n, k;
        cin >> n >> k;
        a.run(n, k);
        b.run(n, k);
        printf("\n");
    }
}
