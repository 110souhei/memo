// 使い方: gen <seed>
// 出力: T / 各ケース「n / a (n 個)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % (rng() % 2 ? 10 : 500);
        long long V = rng() % 2 ? 4 : 2000000000000LL;
        printf("%d\n", n);
        for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % V) - V / 2);
        printf("\n");
    }
}
