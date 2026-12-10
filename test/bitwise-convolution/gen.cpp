// 使い方: gen <seed>
// 出力: T / 各ケース「k / a (2^k 個) / b (2^k 個)」。値は -50 から 50
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int k = rng() % 7, n = 1 << k;
        printf("%d\n", k);
        for (int t = 0; t < 2; t++) {
            for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % 101) - 50);
            printf("\n");
        }
    }
}
