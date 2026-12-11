// 変換は約数・倍数を全部見てメビウス関数 (試し割り) で足す。畳み込みは全ての組 (i, j) を足し込む
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int moebius(int x) {
    int res = 1;
    for (int p = 2; p * p <= x; p++) {
        if (x % p) continue;
        x /= p;
        if (x % p == 0) return 0;
        res = -res;
    }
    if (x > 1) res = -res;
    return res;
}

void print(const vector<ll>& v) {
    for (int i = 1; i < (int)v.size(); i++) printf("%lld ", v[i]);
    printf("\n");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<ll> a(n + 1, 0), b(m + 1, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];

        vector<vector<ll>> t(4, vector<ll>(n + 1, 0));
        for (int d = 1; d <= n; d++) {
            for (int x = d; x <= n; x += d) {
                t[0][d] += a[x];
                t[1][d] += moebius(x / d) * a[x];
                t[2][x] += a[d];
                t[3][x] += moebius(x / d) * a[d];
            }
        }
        for (auto& v : t) print(v);

        int k = max(n, m);
        vector<ll> g(k + 1, 0), l(k + 1, 0);
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) {
            g[gcd(i, j)] += a[i] * b[j];
            ll x = lcm((ll)i, (ll)j);
            if (x <= k) l[x] += a[i] * b[j];
        }
        print(g);
        print(l);
    }
}
