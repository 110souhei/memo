// 1 項ずつ足す。floor / ceil は q を動かして定義どおりに探す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll fl(ll a, ll b) {
    ll q = (ll)floorl((long double)a / b);
    while (q * b > a && b > 0) q--;
    while ((q + 1) * b <= a && b > 0) q++;
    while (q * b > a && b < 0) q++;  // b < 0 のときは a / b >= q ⇔ q * b >= a
    if (b < 0) {
        q = (ll)floorl((long double)a / b);
        while (!(q * b >= a && (q + 1) * b < a)) q += (q * b < a) ? -1 : 1;
    }
    return q;
}
ll ce(ll a, ll b) { return -fl(-a, b); }

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n, m, a, b;
        cin >> n >> m >> a >> b;
        ll s = 0;
        for (ll i = 0; i < n; i++) s += fl(a * i + b, m);
        printf("%lld %lld %lld %lld %lld\n", s, fl(a, m), ce(a, m), fl(b, -m), ce(b, -m));
    }
}
