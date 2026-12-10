// 使い方: gen <seed>
// 出力: n q / a (n 個) / 「l r k lo hi」(q 行、0 <= l < r <= n、k はあとで r - l で割る)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % (rng() % 2 ? 10 : 300), q = 200;
    long long V = rng() % 3 == 0 ? 1 : rng() % 2 ? 6 : 2000000000000LL;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % V) - V / 2);
    printf("\n");
    for (int i = 0; i < q; i++) {
        int l = rng() % n, r = rng() % n;
        if (l > r) swap(l, r);
        long long lo = (long long)(rng() % (V + 2)) - V / 2 - 1, hi = (long long)(rng() % (V + 2)) - V / 2 - 1;
        printf("%d %d %d %lld %lld\n", l, r + 1, (int)(rng() % 1000), lo, hi);
    }
}
