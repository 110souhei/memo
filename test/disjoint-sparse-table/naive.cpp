// 区間を左から順に結合する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n), b(n), c(n);
        for (int i = 0; i < n; i++) cin >> a[i] >> b[i] >> c[i];
        while (q--) {
            int l, r;
            cin >> l >> r;
            ll A = 1, B = 0, s = 0, m = c[l];
            for (int i = l; i < r; i++) {
                A = a[i] * A % MOD, B = (a[i] * B + b[i]) % MOD;
                s += c[i], m = min(m, c[i]);
            }
            printf("%lld %lld %lld %lld\n", A, B, s, m);
        }
    }
}
