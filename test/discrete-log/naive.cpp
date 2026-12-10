// k = 0, 1, ..., m を順に試す (x^k mod m は m 項以内に周期に入るので、それで足りる)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll x, y, m;
        cin >> x >> y >> m;
        ll ans = -1, cur = 1 % m;
        for (ll k = 0; k <= m; k++) {
            if (cur == y % m) { ans = k; break; }
            cur = cur * x % m;
        }
        printf("%lld\n", ans);
    }
}
