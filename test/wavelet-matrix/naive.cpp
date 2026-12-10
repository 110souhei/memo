// 区間を取り出してソートする
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int l, r, k;
        ll lo, hi;
        cin >> l >> r >> k >> lo >> hi;
        k %= r - l;
        vector<ll> v(a.begin() + l, a.begin() + r);
        sort(v.begin(), v.end());
        int c = 0;
        for (ll x : v) if (lo <= x && x < hi) c++;
        printf("%lld %lld %d", v[k], v[v.size() - 1 - k], c);
        auto it = lower_bound(v.begin(), v.end(), lo);
        if (it == v.begin()) printf(" N");
        else printf(" %lld", *prev(it));
        if (it == v.end()) printf(" N");
        else printf(" %lld", *it);
        printf("\n");
    }
}
