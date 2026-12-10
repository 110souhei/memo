// 直線を全部覚えておき、毎回全部調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int k, q;
    cin >> k;
    vector<ll> xs(k);
    for (auto& x : xs) cin >> x;
    cin >> q;
    vector<array<ll, 4>> ls;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            ll a, b;
            cin >> a >> b;
            ls.push_back({a, b, LLONG_MIN, LLONG_MAX});
        } else if (t == 1) {
            ll a, b, l, r;
            cin >> a >> b >> l >> r;
            ls.push_back({a, b, l, r});
        } else {
            ll x;
            cin >> x;
            ll v = LLONG_MAX;
            for (auto& L : ls) if (L[2] <= x && x < L[3]) v = min(v, L[0] * x + L[1]);
            if (v == LLONG_MAX) puts("INF");
            else printf("%lld\n", v);
        }
    }
}
