// 配列をそのまま更新する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        for (auto& x : a) cin >> x;
        while (q--) {
            char c;
            cin >> c;
            if (c == 'a') {
                int l, r;
                ll x;
                cin >> l >> r >> x;
                for (int i = l; i < r; i++) a[i] += x;
            } else if (c == 'p') {
                int i;
                ll x;
                cin >> i >> x;
                a[i] += x;
            } else if (c == 's') {
                int l, r;
                cin >> l >> r;
                ll s = 0;
                for (int i = l; i < r; i++) s += a[i];
                printf("%lld\n", s);
            } else {
                int i;
                cin >> i;
                printf("%lld\n", a[i]);
            }
        }
    }
}
