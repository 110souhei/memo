#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/persistent-segment-tree.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        // 前半: アフィン変換の合成 (f のあとに g をかける)。点更新・点取得・区間の集約を古い版にも行う
        int n, q;
        cin >> n >> q;
        using F = pair<ll, ll>;
        vector<F> a(n);
        for (auto& [x, y] : a) cin >> x >> y;
        auto op = [](F f, F g) { return F{g.first * f.first % mod, (g.first * f.second + g.second) % mod}; };
        PersistentSegmentTree seg(n, op, F{1, 0});
        vector<int> root = {0, seg.build(a)};
        while (q--) {
            int t, v;
            cin >> t >> v;
            if (t <= 1) {
                int k;
                F x;
                cin >> k >> x.first >> x.second;
                root.push_back(t == 0 ? seg.set(root[v], k, x) : seg.apply(root[v], k, x));
            } else if (t == 2) {
                int l, r;
                cin >> l >> r;
                F f = seg.prod(root[v], l, r);
                if (l == 0 && r == n && f != seg.all_prod(root[v])) puts("BAD all_prod");
                printf("%lld %lld\n", f.first, f.second);
            } else {
                int k;
                cin >> k;
                F f = seg.get(root[v], k);
                printf("%lld %lld\n", f.first, f.second);
            }
        }

        // 後半: 値ごとの個数。版 i は先頭 i 個を入れたもの
        int n2, m, q2;
        cin >> n2 >> m >> q2;
        PersistentSegmentTree cnt(m, [](int x, int y) { return x + y; }, 0);
        vector<int> rt = {0};
        rep(i, n2) {
            int x;
            cin >> x;
            rt.push_back(cnt.apply(rt.back(), x, 1));
        }
        while (q2--) {
            int t;
            cin >> t;
            if (t == 4) {
                int i, lo, k;
                cin >> i >> lo >> k;
                printf("%d\n", cnt.max_right(rt[i], lo, [&](int s) { return s <= k; }));
            } else {
                int l, r, lo, k;
                cin >> l >> r >> lo >> k;
                printf("%d\n", cnt.max_right_diff(rt[l], rt[r], lo, minus<int>(), [&](int s) { return s <= k; }));
            }
        }
    }
}
