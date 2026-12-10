// 使い方: gen <seed>
// 出力: T / 各ケース「p q / クエリ q 行 (n k)」。半分は n <= 150、残りは 10^18 まで (Pascal の漸化式で確かめる)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int ps[] = {2, 3, 5, 7, 11, 13, 97, 1009};
    int T = 8;
    printf("%d\n", T);
    while (T--) {
        int p = ps[rng() % 8], q = 30;
        printf("%d %d\n", p, q);
        for (int i = 0; i < q; i++) {
            long long n, k;
            if (rng() % 2) n = rng() % 151, k = (long long)(rng() % 160) - 3;
            else n = 1 + rng() % (long long)1e18, k = rng() % 3 == 0 ? (long long)(rng() % (n + 1)) : (long long)(rng() % 1000);
            printf("%lld %lld\n", n, k);
        }
    }
}
