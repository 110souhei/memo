// 使い方: gen <seed>
// 出力: T / 各ケース「n m / i f j h (m 行、節 (x_i == f) or (x_j == h))」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 6, m = rng() % (3 * n + 1);
        printf("%d %d\n", n, m);
        for (int k = 0; k < m; k++) printf("%d %d %d %d\n", (int)(rng() % n), (int)(rng() % 2), (int)(rng() % n), (int)(rng() % 2));
    }
}
