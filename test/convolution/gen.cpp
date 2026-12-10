// 使い方: gen <seed>
// 出力: T / 各ケース「n m mod / a (n 個) / b (m 個)」。mod = 0 なら整数として (値は -10^8 から 10^8)
// 長さは NTT を使う 33 以上も出す。mod は 998244353, 10^9+7, 2, ランダム (2^31 以下、2^30 以下)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 12;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 3 == 0 ? rng() % 6 : 1 + rng() % 80, m = rng() % 3 == 0 ? rng() % 6 : 1 + rng() % 80;
        long long mods[] = {0, 998244353, 1000000007, 2, (long long)(1 + rng() % (1LL << 31)), (long long)(1 + rng() % (1LL << 30))};
        long long md = mods[rng() % 6];
        printf("%d %d %lld\n", n, m, md);
        for (int t = 0; t < 2; t++) {
            for (int i = 0; i < (t ? m : n); i++) {
                long long x;
                if (md == 0) x = (long long)(rng() % 200000001) - 100000000;
                else x = rng() % 4 == 0 ? md - 1 : (long long)(rng() % md);   // 大きい値を多めに
                printf("%lld ", x);
            }
            printf("\n");
        }
    }
}
