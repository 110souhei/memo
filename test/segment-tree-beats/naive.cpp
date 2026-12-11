#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (1ull << 62);

// 配列をそのまま更新する
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        for (auto& x : a) cin >> x;
        for (int i = 0; i < q; i++) {
            int ty;
            cin >> ty;
            if (ty == 6) {
                int k;
                cin >> k;
                printf("%lld\n", a[k]);
                continue;
            }
            int l, r;
            cin >> l >> r;
            ll x = 0;
            if (ty <= 2) cin >> x;
            ll s = 0, mx = -INF, mn = INF;
            for (int j = l; j < r; j++) {
                if (ty == 0) a[j] = min(a[j], x);
                if (ty == 1) a[j] = max(a[j], x);
                if (ty == 2) a[j] += x;
                s += a[j], mx = max(mx, a[j]), mn = min(mn, a[j]);
            }
            if (ty == 3) printf("%lld\n", s);
            if (ty == 4) printf("%lld\n", mx);
            if (ty == 5) printf("%lld\n", mn);
        }
    }
}
