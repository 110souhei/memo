// 使い方: gen <seed> [big]
// 出力: T / 各ケース: n q / a (n 個) / 各クエリ: l r x (0 <= l <= r <= n)
// 答え: sol.cpp と naive.cpp は各クエリについて count(l,r,x) の値を 1 行ずつ出力する。
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        const int N = 500000;
        const int Q = 500000;
        printf("%d\n", 1);
        printf("\n");
        printf("%d %d\n", N, Q);
        // array values 0..1e9
        for (int i = 0; i < N; ++i) {
            long long v = rng() % 1000000001LL;
            printf("%lld", v);
            if (i + 1 == N) printf("\n");
            else printf(" ");
        }
        // queries: maximize length, random x
        for (int i = 0; i < Q; ++i) {
            long long l = rng() % N;
            long long r = N; // near maximum
            long long x = rng() % 1000000001LL;
            printf("%lld %lld %lld\n", l, r, x);
        }
        return 0;
    }

    int T = 20 + rng() % 31; // 20..50 small cases
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // empty line before each case
        int n = rng() % 9; // 0..8
        if (n == 0) n = rng() % 9; // allow 0
        int q = rng() % 13; // 0..12
        if (n == 0) q = 0; // no queries for empty array

        // generate array
        vector<long long> a(n);
        int pattern = rng() % 4;
        if (pattern == 0) { // all same
            long long val = rng() % 11;
            fill(a.begin(), a.end(), val);
        } else if (pattern == 1) { // all distinct small
            for (int i = 0; i < n; ++i) a[i] = i;
        } else { // random 0..10
            for (int i = 0; i < n; ++i) a[i] = rng() % 11;
        }

        printf("%d %d\n", n, q);
        for (int i = 0; i < n; ++i) {
            printf("%lld", a[i]);
            if (i + 1 == n) printf("\n");
            else printf(" ");
        }

        // generate queries
        for (int i = 0; i < q; ++i) {
            long long l = 0, r = 0;
            if (n > 0) {
                l = rng() % (n + 1);
                r = rng() % (n + 1);
                if (l > r) swap(l, r);
            }
            // x maybe outside typical range (0..10) with small probability
            long long x;
            if (rng() % 5 == 0) {
                x = (long long)(rng() % 5) + 15; // out of normal range
            } else {
                x = rng() % 11;
            }
            printf("%lld %lld %lld\n", l, r, x);
        }
    }
    return 0;
}
