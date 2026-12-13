#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/dynamic-convex-hull.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int Q;
        cin >> Q;
        DynamicHull hull;
        for (int i = 0; i < Q; ++i) {
            int type;
            cin >> type;
            if (type == 1) {
                ll x, y;
                cin >> x >> y;
                hull.insert(x, y);
            } else if (type == 2) {
                ll x, y;
                cin >> x >> y;
                cout << hull.contains(x, y) << '\n';
            } else { // type == 3
                cout << hull.size() << '\n';
            }
        }
    }
    return 0;
}
