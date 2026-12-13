#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/rotating-calipers.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(9);
    while (T--) {
        int N;
        cin >> N;
        vector<pair<ll,ll>> P(N);
        for (int i = 0; i < N; ++i) {
            ll x, y;
            cin >> x >> y;
            P[i] = {x, y};
        }
        double width = polygon_width(P);
        double area = min_area_rectangle(P);
        cout << width << '\n' << area << '\n';
    }
    return 0;
}
