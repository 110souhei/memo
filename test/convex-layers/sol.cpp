#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i= 0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-layers.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<pair<ll,ll>> pts(N);
        for (int i = 0; i < N; ++i) {
            cin >> pts[i].first >> pts[i].second;
        }
        vector<int> layer = ConvexLayer::convex_layers(pts);
        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << layer[i];
        }
        cout << '\n';
    }
    return 0;
}
