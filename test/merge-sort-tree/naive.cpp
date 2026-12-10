#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    int q;
    cin >> q;
    while (q--) {
        int t, l, r;
        ll x;
        cin >> t >> l >> r >> x;
        vector<ll> b(a.begin() + l, a.begin() + r);
        sort(b.begin(), b.end());
        if (t == 1) printf("%d\n", (int)count_if(b.begin(), b.end(), [&](ll v) { return v < x; }));
        if (t == 2) printf("%d\n", (int)count_if(b.begin(), b.end(), [&](ll v) { return v <= x; }));
        if (t == 3) {
            ll hi;
            cin >> hi;
            printf("%d\n", (int)count_if(b.begin(), b.end(), [&](ll v) { return x <= v && v < hi; }));
        }
        if (t == 4) {
            ll s = 0;
            for (ll v : b) if (v < x) s += v;
            printf("%lld\n", s);
        }
        if (t == 5) printf("%lld\n", b[x]);
    }
}
