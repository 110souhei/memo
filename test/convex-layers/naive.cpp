// test/convex-layers/naive.cpp
// 愚直解: 残っている点 p が凸包の境界上にあるのは、残りがすべて p と同じ点のとき、
// または p と別の残りの点 q を通る直線の片側 (直線上を含む) に残りの点がすべてあるとき。
// 境界上の点をまとめて 1 層として取り除くことを繰り返す。O(N^4)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> x(n), y(n);
        for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
        auto cr = [&](int o, int a, int b) {
            return (__int128)(x[a] - x[o]) * (y[b] - y[o]) - (__int128)(y[a] - y[o]) * (x[b] - x[o]);
        };
        vector<int> layer(n, 0), rem(n);
        iota(rem.begin(), rem.end(), 0);
        for (int L = 1; !rem.empty(); L++) {
            vector<int> peel, keep;
            for (int p : rem) {
                bool on = true;
                for (int q : rem) {
                    if (x[q] == x[p] && y[q] == y[p]) continue;
                    on = false;
                    bool le = true, ge = true;
                    for (int r : rem) {
                        __int128 c = cr(p, q, r);
                        if (c < 0) ge = false;
                        if (c > 0) le = false;
                    }
                    if (le || ge) { on = true; break; }
                }
                (on ? peel : keep).push_back(p);
            }
            for (int p : peel) layer[p] = L;
            rem = keep;
        }
        for (int i = 0; i < n; i++) cout << layer[i] << (i + 1 < n ? ' ' : '\n');
        if (n == 0) cout << '\n';
    }
    return 0;
}
