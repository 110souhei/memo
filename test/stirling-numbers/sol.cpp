#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/stirling-numbers.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int case_idx = 0; case_idx < T; ++case_idx) {
        int n, q;
        cin >> n >> q;
        vector<tuple<int,int,int>> qu(q);
        for (int i = 0; i < q; ++i) {
            int t, ii, kk;
            cin >> t >> ii >> kk;
            qu[i] = make_tuple(t, ii, kk);
        }
        // Precompute up to n
        auto c = stirling1(n);
        auto s = stirling2(n);
        auto B = bell(n);
        for (int i = 0; i < q; ++i) {
            int t, ii, kk;
            tie(t, ii, kk) = qu[i];
            ll ans = 0;
            if (t == 1) {
                ans = c[ii][kk];
            } else if (t == 2) {
                ans = s[ii][kk];
            } else { // t == 3
                ans = B[ii];
            }
            cout << ans << '\n';
        }
    }
    return 0;
}
