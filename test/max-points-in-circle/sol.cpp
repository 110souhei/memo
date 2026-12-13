#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/max-points-in-circle.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<pair<double,double>> pts;
        pts.reserve(N);
        for (int i = 0; i < N; ++i) {
            ll x, y;
            cin >> x >> y;
            pts.emplace_back(double(x), double(y));
        }
        double R;
        cin >> R;
        int ans = max_points_in_circle(pts, R);
        cout << ans << '\n';
    }
    return 0;
}
