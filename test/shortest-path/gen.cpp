// 使い方: gen <seed>
// 出力: T / 各ケース「n m s neg directed / u v w (m 行、1-indexed)」
// neg = 1 のときは負の辺 (負閉路も) を含む
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8, m = rng() % 16, s = rng() % n;
        int neg = rng() % 2, directed = neg ? rng() % 4 != 0 : rng() % 2;
        printf("%d %d %d %d %d\n", n, m, s, neg, directed);
        for (int i = 0; i < m; i++) {
            long long w = neg ? (long long)(rng() % 21) - 4 : (long long)(rng() % 20);
            if (rng() % 8 == 0) w *= 100000000000LL;
            if (!neg && w < 0) w = -w;
            printf("%d %d %lld\n", (int)(rng() % n) + 1, (int)(rng() % n) + 1, w);
        }
    }
}
