// 使い方: gen <seed>
// 出力: T / 各ケース「N / 点 (x y) N 行」
// 重なる点ばかり、全部同じ点、縦一列、斜め一列 (x + y や x - y が一定)、大きな座標、N = 0, 1 を混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 8;
        int n = rng() % 6 == 0 ? rng() % 3 : 1 + rng() % 40;
        if (type == 7) n = min(n, 20);   // 重みの合計が long long に収まるように
        printf("%d\n", n);
        long long c = rnd(-5, 5);
        for (int i = 0; i < n; i++) {
            long long x, y;
            if (type == 0) x = rnd(0, 3), y = rnd(0, 3);
            else if (type == 1) x = rnd(-10, 10), y = rnd(-10, 10);
            else if (type == 2) x = rnd(-1000000000, 1000000000), y = rnd(-1000000000, 1000000000);
            else if (type == 3) x = c, y = -c;
            else if (type == 4) {
                x = c, y = rnd(-8, 8);
                if (rng() % 2) swap(x, y);
            } else if (type == 5) {
                x = rnd(-8, 8), y = c - x;
                if (rng() % 2) y = x - c;
            } else if (type == 6) x = rnd(0, 6), y = rnd(0, 6) * 2 - x % 3;
            else x = rnd(-100000000000000000LL, 100000000000000000LL), y = rnd(-100000000000000000LL, 100000000000000000LL);
            printf("%lld %lld\n", x, y);
        }
    }
}
