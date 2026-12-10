#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/dual-segment-tree.hpp"

// 区間アフィン変換・一点取得 (順番が大事な作用素で試す)
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    using F = pair<ll, ll>;  // x -> first * x + second
    auto comp = [](F f, F g) { return F{g.first * f.first % mod, (g.first * f.second + g.second) % mod}; };
    DualSegmentTree seg(n, comp, F{1, 0});
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int l, r;
            ll b, c;
            cin >> l >> r >> b >> c;
            seg.apply(l, r, F{b, c});
        } else {
            int k;
            cin >> k;
            F f = seg.get(k);
            printf("%lld\n", (f.first * a[k] + f.second) % mod);
        }
    }
}
