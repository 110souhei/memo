// 使い方: gen <seed>
// 出力: T / 各ケース「n m k z N / A (n 個) / B (m 個)」 (mod 998244353)
// NTT を通るように長さは 200 まで。B の最後の係数は 0 にしない
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long MOD = 998244353;
    int T = 8;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 2 ? 200 : 8), m = 1 + rng() % (rng() % 2 ? 200 : 8);
        long long k = rng() % 3 ? rng() % 11 : rng() % 1000000000000000001LL;
        int z = rng() % 3 ? 0 : rng() % (n + 1);
        long long N = rng() % 3000;
        bool small = rng() % 2;
        auto val = [&]() { return small ? (long long)(rng() % 3) : (long long)(rng() % MOD); };
        printf("%d %d %lld %d %lld\n", n, m, k, z, N);
        for (int i = 0; i < n; i++) printf("%lld ", val());
        printf("\n");
        for (int i = 0; i < m; i++) {
            long long v = val();
            if (i == m - 1 && v == 0) v = 1;
            printf("%lld ", v);
        }
        printf("\n");
    }
}
