#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-polygon-tangent.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, Q;
        cin >> N >> Q;
        vector<pair<ll,ll>> poly(N);
        for (auto& p : poly) cin >> p.first >> p.second;
        for (int qi = 0; qi < Q; ++qi) {
            ll x, y;
            cin >> x >> y;
            auto res = polygon_tangents(poly, {x, y});
            cout << res.first << ' ' << res.second << '\n';
        }
    }
    return 0;
}
