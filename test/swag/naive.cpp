// deque に入れておき、毎回先頭から順に適用する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod = 998244353;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int q;
        cin >> q;
        deque<pair<ll, ll>> d;
        while (q--) {
            char c;
            cin >> c;
            if (c == 'p') {
                ll a, b;
                cin >> a >> b;
                d.push_back({a, b});
            } else if (c == 'o') {
                d.pop_front();
            } else if (c == 'f') {
                ll x;
                cin >> x;
                for (auto [a, b] : d) x = (a * x + b) % mod;
                printf("%lld\n", x);
            } else {
                if (d.empty()) printf("empty\n");
                else printf("%lld %lld %d\n", d.front().first, d.front().second, (int)d.size());
            }
        }
    }
}
