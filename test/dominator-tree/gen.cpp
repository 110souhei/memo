// 使い方: gen <seed>
// 出力: T / 各ケース「n m root / 辺 (u v) m 行」。自己ループ・多重辺あり。行けない頂点もある
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 10, m = rng() % 25;
        printf("%d %d %d\n", n, m, (int)(rng() % n));
        for (int i = 0; i < m; i++) printf("%d %d\n", (int)(rng() % n), (int)(rng() % n));
    }
}
