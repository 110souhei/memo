// vector をそのまま操作する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll B = 1000003, MD = 998244353;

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
            if (c == 'i') {
                int p, x;
                cin >> p >> x;
                a.insert(a.begin() + p, x);
            } else if (c == 'e') {
                int p;
                cin >> p;
                a.erase(a.begin() + p);
            } else if (c == 'r') {
                int l, r;
                cin >> l >> r;
                reverse(a.begin() + l, a.begin() + r);
            } else if (c == 'a') {
                int l, r, b, cc;
                cin >> l >> r >> b >> cc;
                for (int i = l; i < r; i++) a[i] = (b * a[i] + cc) % MD;
            } else if (c == 's') {
                int l, r;
                cin >> l >> r;
                ll s = 0, h = 0;
                for (int i = l; i < r; i++) s = (s + a[i]) % MD, h = (h * B + a[i]) % MD;
                printf("%lld %lld\n", s, h);
            } else if (c == 't') {
                int p, x;
                cin >> p >> x;
                a[p] = x;
            } else {
                printf("%d:", (int)a.size());
                for (ll x : a) printf(" %lld", x);
                printf("\n");
            }
        }
    }
}
