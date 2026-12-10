// 使い方: gen <seed>
// 出力: T / 各ケース「n m a b」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 100;
    printf("%d\n", T);
    while (T--) {
        long long V = rng() % 2 ? 10 : 1000000;
        long long n = rng() % (rng() % 2 ? 10 : 20000);
        long long m = 1 + rng() % V;
        long long a = (long long)(rng() % (2 * V + 1)) - V, b = (long long)(rng() % (2 * V + 1)) - V;
        printf("%lld %lld %lld %lld\n", n, m, a, b);
    }
}
