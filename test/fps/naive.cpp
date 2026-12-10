// ライブラリを使わず、O(N^2) の漸化式で計算する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> V;
const ll MOD = 998244353;

ll pw(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD;
    return r;
}
ll iv(ll a) { return pw(a, MOD - 2); }

V mul(const V& a, const V& b, int lim = INT_MAX) {
    V c(min<ll>(lim, a.size() + b.size() - 1), 0);
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = 0; j < (int)b.size() && i + j < (int)c.size(); j++) c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
    return c;
}

V inv(const V& f, int n) {
    V g(n, 0);
    ll i0 = iv(f[0]);
    for (int i = 0; i < n; i++) {
        ll s = i == 0 ? 1 : 0;
        for (int j = 1; j <= i && j < (int)f.size(); j++) s = (s - f[j] * g[i - j]) % MOD;
        g[i] = (s % MOD + MOD) * i0 % MOD;
    }
    return g;
}

// f[0] = 1。i g_i = i f_i - sum_{j=1}^{i-1} j g_j f_{i-j}
V lg(const V& f, int n) {
    V g(n, 0);
    for (int i = 1; i < n; i++) {
        ll s = (ll)i * f[i] % MOD;
        for (int j = 1; j < i; j++) s = (s - (ll)j * g[j] % MOD * f[i - j]) % MOD;
        g[i] = (s + MOD) % MOD * iv(i) % MOD;
    }
    return g;
}

// f[0] = 0。i g_i = sum_{j=1}^{i} j f_j g_{i-j}
V ex(const V& f, int n) {
    V g(n, 0);
    g[0] = 1;
    for (int i = 1; i < n; i++) {
        ll s = 0;
        for (int j = 1; j <= i; j++) s = (s + (ll)j * f[j] % MOD * g[i - j]) % MOD;
        g[i] = s * iv(i) % MOD;
    }
    return g;
}

V powr(V f, ll k, int n) {
    V r(n, 0);
    r[0] = 1;
    f.resize(n);
    for (; k; k >>= 1) {
        if (k & 1) r = mul(r, f, n);
        f = mul(f, f, n);
    }
    r.resize(n);
    return r;
}

void print(const V& f) {
    printf("%d:", (int)f.size());
    for (auto x : f) printf(" %lld", x);
    printf("\n");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, z;
        ll k, N;
        cin >> n >> m >> k >> z >> N;
        V A(n), B(m);
        for (auto& x : A) cin >> x;
        for (auto& x : B) cin >> x;
        V Fi = A, F1 = A, F0 = A, Fz = A;
        if (Fi[0] == 0) Fi[0] = 1;
        F1[0] = 1, F0[0] = 0;
        for (int i = 0; i < z; i++) Fz[i] = 0;

        print(mul(A, B));
        print(inv(Fi, n));
        print(lg(F1, n));
        print(ex(F0, n));
        print(powr(Fz, k, n));

        // 筆算の割り算
        if (n < m) {
            print(V());
            print(A);
        } else {
            V r = A, q(n - m + 1, 0);
            ll ib = iv(B[m - 1]);
            for (int i = n - m; i >= 0; i--) {
                q[i] = r[i + m - 1] * ib % MOD;
                for (int j = 0; j < m; j++) r[i + j] = ((r[i + j] - q[i] * B[j]) % MOD + MOD) % MOD;
            }
            r.resize(m - 1);
            print(q);
            print(r);
        }

        // B / Fi を N 項目まで展開
        V S(N + 1, 0);
        ll i0 = iv(Fi[0]);
        for (ll i = 0; i <= N; i++) {
            ll s = i < m ? B[i] : 0;
            for (int j = 1; j < n && j <= i; j++) s = (s - Fi[j] * S[i - j]) % MOD;
            S[i] = (s % MOD + MOD) * i0 % MOD;
        }
        printf("%lld\n", S[N]);

        ll e = 0;
        for (int i = n - 1; i >= 0; i--) e = (e * B[0] + A[i]) % MOD;
        printf("%lld\n", e);
    }
}
