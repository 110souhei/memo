#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/polygon.hpp"

// 多角形: 面積の 2 倍 (符号付き)、格子点の数 (座標が小さいときだけ)、各点の内外 (凸なら O(log N) 版も)
// 線分: 各組が交わるか
int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, n;
        cin >> type >> n;
        if (type == 1) {
            while (n--) {
                pair<ll, ll> s[4];
                for (auto& [x, y] : s) cin >> x >> y;
                putchar('0' + segments_intersect(s[0], s[1], s[2], s[3]));
            }
            puts("");
            continue;
        }
        int conv, q;
        cin >> conv;
        vector<pair<ll, ll>> ps(n);
        ll mx = 0;
        for (auto& [x, y] : ps) cin >> x >> y, mx = max({mx, abs(x), abs(y)});
        printf("%lld", signed_area2(ps));
        if (n >= 3 && mx <= 100) {
            auto [in, on] = lattice_points(ps);
            printf(" %lld %lld", in, on);
        }
        puts("");
        cin >> q;
        string a, b;
        while (q--) {
            pair<ll, ll> p;
            cin >> p.first >> p.second;
            a += '0' + point_in_polygon(ps, p);
            if (conv) b += '0' + point_in_convex_polygon(ps, p);
        }
        puts(a.c_str());
        if (conv) puts(b.c_str());
    }
}
