#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-hull.hpp"

// 凸包の頂点 (反時計回り) と面積の 2 倍
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<ll, ll>> ps(n);
        for (auto& [x, y] : ps) cin >> x >> y;
        auto h = convex_hull(ps);
        printf("%d:", (int)h.size());
        for (auto [x, y] : h) printf(" (%lld,%lld)", x, y);
        printf(" %lld\n", (ll)polygon_area2(h));
    }
}
