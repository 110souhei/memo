// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v (m 行、無向辺)」。非連結・多重辺・自己ループあり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8, m = rng() % 12;
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % 5 ? rng() % n : u;
            if (rng() % 2 && n > 1) v = (u + 1) % n;  // 木っぽい辺を増やして橋が出やすくする
            printf("%d %d\n", u, v);
        }
    }
}
