// ブラウンフォースで単純な分数計算を行う
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        string op;
        cin >> op;
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            ll a, b, c, d;
            cin >> a >> b >> c >> d;
            __int128 num, den;
            if (op == "+") {
                num = (__int128)a * d + (__int128)c * b;
                den = (__int128)b * d;
            } else if (op == "-") {
                num = (__int128)a * d - (__int128)c * b;
                den = (__int128)b * d;
            } else if (op == "*") {
                num = (__int128)a * c;
                den = (__int128)b * d;
            } else { // "/"
                num = (__int128)a * d;
                den = (__int128)b * c;
            }
            ll n = (ll)num;
            ll dd = (ll)den;
            ll g = std::gcd(std::abs(n), std::abs(dd));
            n /= g;
            dd /= g;
            if (dd < 0) { n = -n; dd = -dd; }
            cout << n << " " << dd << "\n";
        } else if (op == "cmp") {
            ll a, b, c, d;
            cin >> a >> b >> c >> d;
            // Normalize denominators to be positive for correct comparison
            if (b < 0) { a = -a; b = -b; }
            if (d < 0) { c = -c; d = -d; }
            __int128 left  = (__int128)a * d;
            __int128 right = (__int128)c * b;
            int eq  = (left == right);
            int neq = (left != right);
            int lt  = (left < right);
            int le  = (left <= right);
            int gt  = (left > right);
            int ge  = (left >= right);
            cout << eq << " " << neq << " " << lt << " " << le << " "
                 << gt << " " << ge << "\n";
        } else if (op == "f") {          // floor
            ll a, b;
            cin >> a >> b;
            ll p = a, q = b;
            if (q < 0) { p = -p; q = -q; }
            ll ans;
            if (p >= 0) ans = p / q;
            else ans = -(( -p + q - 1 ) / q);
            cout << ans << "\n";
        } else if (op == "c") {          // ceil
            ll a, b;
            cin >> a >> b;
            ll p = a, q = b;
            if (q < 0) { p = -p; q = -q; }
            ll ans;
            if (p >= 0) ans = (p + q - 1) / q;
            else ans = -((-p) / q);
            cout << ans << "\n";
        } else if (op == "mix") {
            ll a, b, c;
            cin >> a >> b >> c;
            __int128 num = (__int128)a + (__int128)b * c;
            __int128 den = (__int128)b;
            ll n = (ll)num;
            ll dd = (ll)den;
            ll g = std::gcd(std::abs(n), std::abs(dd));
            n /= g;
            dd /= g;
            if (dd < 0) { n = -n; dd = -dd; }
            cout << n << " " << dd << "\n";
        } else {
            // Unrecognized operation; do nothing
        }
    }
    return 0;
}
