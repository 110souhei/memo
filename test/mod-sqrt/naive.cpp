// x = 0, 1, ..., p - 1 を順に試し、最初に x^2 ≡ a となるもの
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll a, p;
        cin >> a >> p;
        ll ans = -1;
        for (ll x = 0; x < p; x++) if (x * x % p == a % p) { ans = x; break; }
        printf("%lld\n", ans);
    }
}
