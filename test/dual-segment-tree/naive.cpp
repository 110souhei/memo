// 配列に直接かける
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int l, r;
            ll b, c;
            cin >> l >> r >> b >> c;
            for (int i = l; i < r; i++) a[i] = (b * a[i] + c) % MOD;
        } else {
            int k;
            cin >> k;
            printf("%lld\n", a[k]);
        }
    }
}
