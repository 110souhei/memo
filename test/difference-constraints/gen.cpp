// 使い方: gen <seed>
// 出力: T / 各ケース「n m s t / u v w (m 行、x_v - x_u <= w)」
// 愚直解が総当たりなので n <= 4、|w| は小さく
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 5;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 4, m = rng() % 7;
        printf("%d %d %d %d\n", n, m, (int)(rng() % n), (int)(rng() % n));
        for (int i = 0; i < m; i++) printf("%d %d %d\n", (int)(rng() % n), (int)(rng() % n), (int)(rng() % 8) - 3);
    }
}
