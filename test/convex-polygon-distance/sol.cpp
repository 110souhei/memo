#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-polygon-distance.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int nP, nQ;
        cin >> nP >> nQ;
        vector<P> Ppoly(nP), Qpoly(nQ);
        for (int i = 0; i < nP; ++i) {
            ll x, y;
            cin >> x >> y;
            Ppoly[i] = { (int)x, (int)y };
        }
        for (int i = 0; i < nQ; ++i) {
            ll x, y;
            cin >> x >> y;
            Qpoly[i] = { (int)x, (int)y };
        }
        double ans = ConvexPolygonDistance::convex_polygon_distance(Ppoly, Qpoly);
        printf("%.6f\n", ans);
    }
    return 0;
}
