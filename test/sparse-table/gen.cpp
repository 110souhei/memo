// 使い方: gen <seed>
// 出力: n q / a (n 個) / l r (q 行、0 <= l < r <= n)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % (rng() % 2 ? 10 : 1000), q = 200;
    long long V = rng() % 2 ? 10 : 1000000000000LL;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % V) - V / 2);
    printf("\n");
    for (int i = 0; i < q; i++) {
        int l = rng() % n, r = rng() % n;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r + 1);
    }
}
