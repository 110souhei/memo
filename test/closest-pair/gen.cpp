// 使い方: gen <seed>
// 出力: T / 各ケース「n / 点 n 行」。座標は ±C (C は 5 か 10^9)。重なる点や一直線上の点を含む
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int n = 2 + rng() % 60, type = rng() % 4;
        long long C = rng() % 2 ? 5 : 1000000000;
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            long long x = (long long)(rng() % (2 * C + 1)) - C, y = (long long)(rng() % (2 * C + 1)) - C;
            if (type == 1) x = 0;            // 縦一直線
            if (type == 2) y = x;            // 斜め一直線
            printf("%lld %lld\n", x, y);
        }
    }
}
