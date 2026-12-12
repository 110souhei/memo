// n <= 200: パスカルの三角形 mod m
// n <= 10^5: C(n, k) を素因数分解してから mod m で掛ける (ルジャンドルの公式)
// min(k, n-k) <= 100: 分子 n(n-1)...(n-k+1) を分母 k! で約分してから mod m で掛ける
// それ以外は "-"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    const int N = 100000;
    vector<int> primes;
    vector<bool> comp(N + 1);
    for (int i = 2; i <= N; i++) if (!comp[i]) {
        primes.push_back(i);
        for (ll j = (ll)i * i; j <= N; j += i) comp[j] = true;
    }
    int T;
    scanf("%d", &T);
    while (T--) {
        int m, q;
        scanf("%d %d", &m, &q);
        vector<vector<ll>> c(201, vector<ll>(201));
        for (int i = 0; i <= 200; i++) {
            c[i][0] = 1 % m;
            for (int j = 1; j <= i; j++) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % m;
        }
        while (q--) {
            ll n, k;
            scanf("%lld %lld", &n, &k);
            ll res = 1 % m;
            if (k < 0 || k > n) res = 0;
            else if (n <= 200) res = c[n][k];
            else if (n <= N) {
                for (int p : primes) {
                    if (p > n) break;
                    int e = 0;
                    for (ll b = p; b <= n; b *= p) e += n / b - k / b - (n - k) / b;
                    while (e--) res = res * p % m;
                }
            } else if (min(k, n - k) <= 100) {
                k = min(k, n - k);
                vector<ll> a;
                for (int i = 0; i < k; i++) a.push_back(n - i);
                for (int i = 2; i <= k; i++) {
                    ll d = i;
                    for (ll& x : a) {
                        ll g = gcd(x, d);
                        x /= g, d /= g;
                    }
                }
                for (ll x : a) res = x % m * res % m;
            } else {
                puts("-");
                continue;
            }
            printf("%lld\n", res);
        }
    }
}
