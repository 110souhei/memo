// 使い方: gen <seed>
// 出力: T / 各ケース「n k / 長方形 xl yl xr yr が n 行」
// 小さい座標 (-3〜10)、同じ長方形ばかり、入れ子、辺で接するもの、中くらい (0〜1000、n 多め)、大きい座標 (±10^9) を混ぜる
// 空の長方形 (xl >= xr か yl >= yr) と n = 0、k > n も含む
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); };
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 6;
        int n = type == 4 ? rng() % 60 : rng() % 9;
        ll lo = -3, hi = 10;
        if (type == 4) lo = 0, hi = 1000;
        if (type == 5) lo = -1000000000, hi = 1000000000;
        vector<array<ll, 4>> rs;
        // 区間の両端。たまに並べ替えずに出して空の長方形を作る
        auto seg = [&](ll& a, ll& b) {
            a = rnd(lo, hi), b = rnd(lo, hi);
            if (rng() % 6 && a > b) swap(a, b);
        };
        if (type == 1) {
            ll xl, xr, yl, yr;
            seg(xl, xr), seg(yl, yr);
            for (int i = 0; i < n; i++) {
                if (rng() % 4 == 0) seg(xl, xr), seg(yl, yr);
                rs.push_back({xl, yl, xr, yr});
            }
        } else if (type == 2) {
            ll cx = rnd(0, 6), cy = rnd(0, 6);
            for (int i = 0; i < n; i++) {
                ll dx = rnd(0, 4), dy = rnd(0, 4);
                rs.push_back({cx - dx, cy - dy, cx + rnd(0, 4), cy + rnd(0, 4)});
            }
        } else if (type == 3) {
            // 格子に沿った長方形 (辺や角で接しやすい)
            for (int i = 0; i < n; i++) {
                ll x = rnd(0, 3) * 3, y = rnd(0, 3) * 3;
                rs.push_back({x, y, x + rnd(0, 2) * 3, y + rnd(0, 2) * 3});
            }
        } else {
            for (int i = 0; i < n; i++) {
                ll xl, xr, yl, yr;
                seg(xl, xr), seg(yl, yr);
                rs.push_back({xl, yl, xr, yr});
            }
        }
        int k = 1 + rng() % (n + 3);
        printf("%d %d\n", n, k);
        for (auto& r : rs) printf("%lld %lld %lld %lld\n", r[0], r[1], r[2], r[3]);
    }
}
