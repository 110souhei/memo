// test/max-inscribed-circle/sol.cpp
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;   // use long long

#include "../../Geometry/max-inscribed-circle.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<P> poly;
        poly.reserve(n);
        for (int i = 0; i < n; ++i) {
            ll x, y;
            cin >> x >> y;
            poly.emplace_back(x, y);
        }
        double ans = max_inscribed_radius(poly);
        printf("%.9f\n", ans);
    }
    return 0;
}
