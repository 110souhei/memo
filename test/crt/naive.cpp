// 法の最小公倍数を直接求め、候補を全部調べる。最初の法が大きいときは、その法で x を固定して他の小さい法の範囲だけ動かす
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int k;
        cin >> k;
        vector<ll> r(k), m(k);
        for (int i = 0; i < k; i++) cin >> r[i] >> m[i], r[i] = (r[i] % m[i] + m[i]) % m[i];
        ll l = 1;
        for (ll x : m) l = l / __gcd(l, x) * x;
        ll ans = -1;
        if (k == 0) ans = 0;
        else {
            // x = r[0] + m[0] * s (0 <= s < l / m[0]) を全部試す
            for (ll s = 0; s < l / m[0]; s++) {
                ll x = r[0] + m[0] * s;
                bool ok = true;
                for (int i = 0; i < k; i++) ok &= x % m[i] == r[i];
                if (ok) { ans = x; break; }
            }
        }
        if (ans == -1) puts("-1");
        else printf("%lld %lld\n", ans, l);
    }
}
