// 使い方: gen <seed> [big]
// 出力:
//   T
//   (blank line)
//   W n
//   w v c   (for each item, on its own line)
//   ...
//   (blank line before each case)
// 答え:
//   For each case: one line containing W+1 integers dp[0] dp[1] … dp[W] separated by spaces.
//   dp[c] は合計重量 ≤ c で得られる最大価値。到達できない容量は -(1LL<<60) とする。
//   すべての数は 64‑bit signed 整数で出力する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";

    if (big) {
        // One large test case
        int T = 1;
        printf("%d\n", T);
        // blank line before case
        printf("\n");
        int W = 100000;
        int n = 100;
        printf("%d %d\n", W, n);
        for (int i = 0; i < n; ++i) {
            long long w = 1; // worst case for algorithm
            long long v = rng() % 11;   // 0..10
            long long c = rng() % 11;   // 0..10
            printf("%lld %lld %lld\n", w, v, c);
        }
        return 0;
    }

    // Small random test cases
    int T = 20 + rng() % 31; // 20..50
    printf("%d\n", T);
    while (T--) {
        // blank line to separate cases
        printf("\n");

        // decide case type
        int n;
        bool zeroItems = (rng() % 6) == 0; // 1/6 chance zero items
        if (zeroItems) n = 0;
        else n = 1 + rng() % 8; // 1..8 items

        long long W = rng() % 21; // 0..20

        // Sometimes make all items overweight
        bool overweight = (rng() % 4) == 0 && n > 0;
        printf("%lld %d\n", W, n);
        for (int i = 0; i < n; ++i) {
            long long w, v, c;
            if (overweight && rng() % 3 == 0) {
                w = W + 1 + rng() % 10; // definitely too heavy
            } else {
                w = 1 + rng() % 10; // 1..10
            }
            v = rng() % 11;   // 0..10
            c = rng() % 11;   // 0..10
            printf("%lld %lld %lld\n", w, v, c);
        }
    }
    return 0;
}
