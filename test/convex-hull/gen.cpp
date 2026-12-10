// 使い方: gen <seed>
// 出力: T / 各ケース「n / x y (n 行)」。重複・一直線上の点を多く含む
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 12, mode = rng() % 4;
        long long V = mode == 0 ? 1000000000 : 3;
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            long long x = (long long)(rng() % (2 * V + 1)) - V, y = (long long)(rng() % (2 * V + 1)) - V;
            if (mode == 3) y = 2 * x + 1;  // 全部一直線
            printf("%lld %lld\n", x, y);
        }
    }
}
