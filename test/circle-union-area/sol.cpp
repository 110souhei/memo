// test/circle-union-area/sol.cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "../../Geometry/circle-union-area.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<tuple<ll,ll,ll>> circles;
        circles.reserve(N);
        for (int i = 0; i < N; ++i) {
            ll x, y, r;
            cin >> x >> y >> r;
            circles.emplace_back(x, y, r);
        }
        printf("%.9f\n", circle_union_area(circles));
        if (N >= 2) {
            printf("%.9f\n",
                circle_intersection_area(circles[0], circles[1]));
        }
    }
    return 0;
}
