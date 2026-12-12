// 使い方: gen <seed>
// 出力: T / 各ケース「n / 点 n 行」。0 <= n <= 60、座標の絶対値は 10^9 以下
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); };
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 3 ? rnd(2, 60) : rnd(0, 6), type = rng() % 8;
        const long long Cs[] = {2, 5, 100, 1000000000};
        long long C = Cs[rng() % 4];
        long long sx = rnd(-C, C), sy = rnd(-C, C), th = rnd(0, 1);
        double a = rnd(1, 1000) / 1000.0;
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            long long x = rnd(-C, C), y = rnd(-C, C);
            if (type == 1) x = sx, y = sy;                    // 全部同じ点
            if (type == 2) (th ? x : y) = sx;                 // 縦・横の一直線
            if (type == 3) y = th ? x : -x;                   // 斜めの一直線
            if (type == 4) (rng() % 2 ? x : y) = rng() % 2 ? C : -C;   // 正方形の辺の上 (平行な辺)
            if (type == 5) x = rng() % 2 ? C : -C, y = rng() % 2 ? C : -C;   // 正方形の頂点だけ
            if (type == 6 || type == 7) {                     // 円・楕円の上 (凸包の頂点が多い)
                double t = rnd(0, 1000000) / 1000000.0 * 2 * acos(-1.0);
                x = llround(C * cos(t)), y = llround(C * sin(t) * (type == 7 ? a : 1));
            }
            printf("%lld %lld\n", x, y);
        }
    }
}
