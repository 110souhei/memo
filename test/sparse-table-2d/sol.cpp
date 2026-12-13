#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/sparse-table-2d.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int H, W, Q;
        cin >> H >> W >> Q;
        vector<vector<ll>> a(H, vector<ll>(W));
        for (int i = 0; i < H; ++i)
            for (int j = 0; j < W; ++j)
                cin >> a[i][j];
        SparseTable2D<ll> st(a);
        for (int q = 0; q < Q; ++q) {
            int r1, c1, r2, c2;
            cin >> r1 >> c1 >> r2 >> c2;
            ll ans = st.query(r1, c1, r2, c2);
            printf("%lld\n", ans);
        }
    }
    return 0;
}
