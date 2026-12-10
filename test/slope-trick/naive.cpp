// f を整数点 [-W, W] の値の配列で持つ (W = 1000)。問い合わせる x は [-20, 20]、折れ点もその近くにしかないので、
// 端の誤差 (窓の外を見られないぶん) は中まで届かない
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int W = 1000;

int main() {
    int q;
    cin >> q;
    vector<ll> f(2 * W + 1, 0);
    auto at = [&](int x) -> ll& { return f[x + W]; };
    while (q--) {
        int t;
        ll a, b;
        cin >> t >> a >> b;
        if (t <= 3) {
            for (int x = -W; x <= W; x++) {
                if (t == 0) at(x) += a;
                if (t == 1 || t == 3) at(x) += max(0LL, x - a);
                if (t == 2 || t == 3) at(x) += max(0LL, a - x);
            }
        } else if (t == 4) {
            for (int x = -W + 1; x <= W; x++) at(x) = min(at(x), at(x - 1));
        } else if (t == 5) {
            for (int x = W - 1; x >= -W; x--) at(x) = min(at(x), at(x + 1));
        } else if (t == 6) {
            vector<ll> g(2 * W + 1, LLONG_MAX);
            for (int x = -W; x <= W; x++)
                for (ll y = x - b; y <= x - a; y++) if (-W <= y && y <= W) g[x + W] = min(g[x + W], at(y));
            for (int x = -W; x <= W; x++) if (g[x + W] != LLONG_MAX) at(x) = g[x + W];
        } else if (t == 7) printf("%lld\n", at(a));
        else printf("%lld\n", *min_element(f.begin(), f.end()));
    }
}
