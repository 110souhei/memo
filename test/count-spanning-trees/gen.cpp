// 使い方: gen <seed> [big]
// 出力: T / 各ケースの前に空行 / "n m" / 辺 "u v" が m 行 (0-indexed。自己ループと多重辺を含む)
// 答え: 各ケース 1 行に全域木の個数 mod 998244353 (多重辺は別の辺として数え、自己ループは使わない)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    int T = big ? 1 : 40;
    printf("%d\n", T);
    while (T--) {
        int n = big ? 500 : 1 + rng() % 6;
        int m = big ? 100000 : rng() % 11;
        printf("\n%d %d\n", n, m);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (!big && rng() % 3 == 0 && i > 0 && n > 1) v = (u + 1) % n;   // 小さいケースは連結になりやすくする
            printf("%d %d\n", u, v);
        }
    }
}
