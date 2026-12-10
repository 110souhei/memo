// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v w (m 行、無向辺)」。非連結・多重辺・自己ループ・負のコストもあり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 6, m = rng() % 11;
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; i++) printf("%d %d %d\n", (int)(rng() % n), (int)(rng() % n), (int)(rng() % 9) - 3);
    }
}
