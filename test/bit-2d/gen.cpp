// 使い方: gen <seed>
// 出力: T / 各ケース「q / クエリ q 行」。座標は -C から C (C は 3 か 10^9)
// クエリ: "a x y w" 点 (x, y) に w を足す / "s xl xr yl yr" 長方形の和 (空や逆向きもある)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 15;
    printf("%d\n", T);
    while (T--) {
        long long C = rng() % 2 ? 3 : 1000000000;
        auto rc = [&]() { return (long long)(rng() % (2 * C + 1)) - C; };
        int q = 1 + rng() % 40;
        printf("%d\n", q);
        vector<pair<long long, long long>> pts;
        for (int i = 0; i < q; i++) {
            if (rng() % 2) {
                long long x, y;
                if (!pts.empty() && rng() % 3 == 0) tie(x, y) = pts[rng() % pts.size()];   // 同じ点に何度も
                else x = rc(), y = rc();
                pts.emplace_back(x, y);
                printf("a %lld %lld %lld\n", x, y, (long long)(rng() % 2001) - 1000);
            } else {
                long long xl = rc(), xr = rc(), yl = rc(), yr = rc();
                if (rng() % 4) { if (xl > xr) swap(xl, xr); if (yl > yr) swap(yl, yr); }
                printf("s %lld %lld %lld %lld\n", xl, xr, yl, yr);
            }
        }
    }
}
