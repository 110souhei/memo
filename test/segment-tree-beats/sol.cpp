#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/segment-tree-beats.hpp"

// 出力: 和・最大・最小・a[k] のクエリの答え (空区間の最大は -INF、最小は INF)
// 全部 0 の列は SegmentTreeBeats(n) で作る
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        rep(i, n) cin >> a[i];
        bool zero = all_of(a.begin(), a.end(), [](ll x) { return x == 0; });
        SegmentTreeBeats seg = zero ? SegmentTreeBeats(n) : SegmentTreeBeats(a);
        rep(i, q) {
            int ty;
            cin >> ty;
            if (ty == 6) {
                int k;
                cin >> k;
                printf("%lld\n", seg.get(k));
                continue;
            }
            int l, r;
            cin >> l >> r;
            ll x = 0;
            if (ty <= 2) cin >> x;
            if (ty == 0) seg.chmin(l, r, x);
            if (ty == 1) seg.chmax(l, r, x);
            if (ty == 2) seg.add(l, r, x);
            if (ty == 3) printf("%lld\n", seg.get_sum(l, r));
            if (ty == 4) printf("%lld\n", seg.get_max(l, r));
            if (ty == 5) printf("%lld\n", seg.get_min(l, r));
        }
    }
}
