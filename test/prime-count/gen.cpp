// 使い方: gen <seed>
// 出力: T / 各ケース N (0 <= N <= 10^6)
// 小さい N、平方数 (素数の平方を含む) の前後、素数の前後、ランダム、上限を混ぜる
#include <bits/stdc++.h>
using namespace std;

bool is_prime(long long x) {
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; d++) if (x % d == 0) return false;
    return true;
}

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long MX = 1000000;
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 6;
        long long d = (long long)(rng() % 3) - 1, n;
        if (type == 0) n = rng() % 3 == 0 ? rng() % 5 : rng() % 101;
        else if (type == 1) {
            long long k = 1 + rng() % 1000;
            n = k * k + d;
        } else if (type == 2) {
            long long p = 2 + rng() % 1000;
            while (!is_prime(p)) p++;
            n = p * p + d;
        } else if (type == 3) {
            long long p = 2 + rng() % (MX - 100);
            while (!is_prime(p)) p++;
            n = p + d;
        } else if (type == 4) n = rng() % (MX + 1);
        else n = MX - rng() % 3;
        n = max(0LL, min(n, MX));
        printf("%lld\n", n);
    }
}
