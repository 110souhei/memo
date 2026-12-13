// 使い方: gen <seed> [big]
// 出力: T / 各ケースの前に空行 / "n" / f[0] .. f[2^n - 1] / g[0] .. g[2^n - 1] (値は 0 以上 998244353 未満)
// 答え: 各ケース 1 行に h[S] = Σ_{T ⊆ S} f[T] g[S \ T] mod 998244353 を S = 0 .. 2^n - 1 の順に空白区切りで
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    const long long MOD = 998244353;
    int T = big ? 1 : 30;
    printf("%d\n", T);
    while (T--) {
        int n = big ? 20 : rng() % 7;
        int kind = rng() % 4;   // 0: 小さい値 / 1: mod 近くの値 (積のあふれを見る) / 2, 3: 一様
        printf("\n%d\n", n);
        for (int rep2 = 0; rep2 < 2; rep2++) {
            for (int i = 0; i < (1 << n); i++) {
                long long x;
                if (big || kind >= 2) x = rng() % MOD;
                else if (kind == 0) x = rng() % 11;
                else x = MOD - 1 - rng() % 3;
                printf("%lld%c", x, i + 1 == (1 << n) ? '\n' : ' ');
            }
        }
    }
}
