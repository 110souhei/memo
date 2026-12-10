// 区間を直接なめる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;
        ll mn = a[l], mx = a[l], g = a[l];
        for (int i = l; i < r; i++) mn = min(mn, a[i]), mx = max(mx, a[i]), g = gcd(g, a[i]);
        printf("%lld %lld %lld\n", mn, mx, g);
    }
}
