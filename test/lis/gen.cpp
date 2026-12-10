// 使い方: gen <seed>
// 出力: T / 各ケース「n / a (n 個)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 13, V = 1 + rng() % (rng() % 2 ? 4 : 1000);
        printf("%d\n", n);
        for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % V) - V / 2);
        printf("\n");
    }
}
