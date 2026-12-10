// 加算した点を全部持ち、長方形の和は全点を見る
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int q;
        cin >> q;
        vector<array<ll, 3>> pts;
        while (q--) {
            char c;
            cin >> c;
            if (c == 'a') {
                ll x, y, w;
                cin >> x >> y >> w;
                pts.push_back({x, y, w});
            } else {
                ll xl, xr, yl, yr, s = 0;
                cin >> xl >> xr >> yl >> yr;
                for (auto& p : pts) if (xl <= p[0] && p[0] < xr && yl <= p[1] && p[1] < yr) s += p[2];
                printf("%lld\n", s);
            }
        }
    }
}
