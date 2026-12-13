#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i = 0; i < (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/rectangle-sum.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, Q;
        cin >> N >> Q;
        vector<array<ll,3>> pts;
        pts.reserve(N);
        for (int i = 0; i < N; i++) {
            ll x, y, w;
            cin >> x >> y >> w;
            pts.push_back({x, y, w});
        }
        vector<array<ll,4>> qs;
        qs.reserve(Q);
        for (int i = 0; i < Q; i++) {
            ll l, d, r, u;
            cin >> l >> d >> r >> u;
            qs.push_back({l, d, r, u});
        }
        vector<ll> ans = rectangle_sum(pts, qs);
        for (ll v : ans) {
            cout << v << '\n';
        }
    }
    return 0;
}
