#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/kd-tree.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, Q;
        cin >> N >> Q;
        vector<pair<ll,ll>> pts(N);
        for (int i = 0; i < N; ++i) {
            cin >> pts[i].first >> pts[i].second;
        }
        KDTree tree(pts);
        for (int i = 0; i < Q; ++i) {
            int type;
            cin >> type;
            if (type == 0) {
                ll x, y;
                cin >> x >> y;
                cout << tree.nearest(x, y) << '\n';
            } else { // type == 1
                ll x1, x2, y1, y2;
                cin >> x1 >> x2 >> y1 >> y2;
                cout << tree.count_rect(x1, x2, y1, y2) << '\n';
            }
        }
    }
    return 0;
}
