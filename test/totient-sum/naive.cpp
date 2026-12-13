// ブラウズ力: 0〜10000 の N に対し φ(i) を試し割法で計算して合計
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 998244353;

    long long T;
    if (!(cin >> T)) return 0;
    for (long long cs = 0; cs < T; ++cs) {
        long long N;
        cin >> N;
        long long ans = 0;
        for (long long i = 1; i <= N; ++i) {
            long long n = i;
            long long r = i;
            for (long long p = 2; p * p <= n; ++p) {
                if (n % p == 0) {
                    while (n % p == 0) n /= p;
                    r -= r / p;
                }
            }
            if (n > 1) r -= r / n;
            ans += r;
            if (ans >= MOD) ans -= MOD;
        }
        cout << ans % MOD << '\n';
    }
    return 0;
}
