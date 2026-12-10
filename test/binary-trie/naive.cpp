// multiset で全部調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int q;
    cin >> q;
    multiset<ll> s;
    while (q--) {
        int t;
        ll a, b;
        cin >> t >> a >> b;
        if (t == 0) s.insert(a);
        else if (t == 1) {
            auto it = s.find(a);
            if (it != s.end()) s.erase(it);
        } else if (t == 2) printf("%lld\n", (ll)s.count(a));
        else if (t == 3 || t == 4) {
            ll r = -1;
            for (ll y : s) r = r < 0 ? (y ^ a) : (t == 3 ? min(r, y ^ a) : max(r, y ^ a));
            printf("%lld\n", r);
        } else if (t == 5) {
            vector<ll> v;
            for (ll y : s) v.push_back(y ^ b);
            sort(v.begin(), v.end());
            printf("%lld\n", a < (ll)v.size() ? v[a] : -1LL);
        } else {
            ll c = 0;
            for (ll y : s) if ((y ^ b) < a) c++;
            printf("%lld\n", c);
        }
    }
}
