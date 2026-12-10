// 使い方: gen <seed>
// 出力: T / 各ケース「n m k / s_1 ... s_k (始点) / u v w (m 行、有向、w は 0 か 1)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 2 ? 8 : 100), m = rng() % (3 * n + 1), k = 1 + rng() % 3;
        printf("%d %d %d\n", n, m, k);
        for (int i = 0; i < k; i++) printf("%d ", (int)(rng() % n));
        printf("\n");
        for (int i = 0; i < m; i++) printf("%d %d %d\n", (int)(rng() % n), (int)(rng() % n), (int)(rng() % 2));
    }
}
