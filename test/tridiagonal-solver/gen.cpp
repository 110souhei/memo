// 使い方: gen <seed> [big]
// 出力: T / 各ケース「type n」 / A (n) / B (n) / C (n) / D (n)
//   type: 0=solve_tridiagonal, 1=solve_cyclic_tridiagonal
//   n: 0 <= n <= 1e6
//   A,B,C,D: double values (整数), space separated, one line per array
//     (若 n == 0 は 0 要素なのでその行を出力しない)
//   すべての値は -9..9 で、|b[i]| >= |a[i]|+|c[i]|+1 を満たす
// 答え: sol.cpp と naive.cpp が各ケースに対し、
//   - solve_tridiagonal なら x[0] … x[n-1] を 9桁小数で出力
//   - solve_cyclic_tridiagonal なら同様に 9桁小数で出力
//   sol.cpp は結果が正しいか検証し、naive.cpp は同様に検証している
//
//   必ず sol.cpp と naive.cpp の出力を比較し、差異があれば不正。
//   それ以外は入力と出力が一致すれば OK。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && strcmp(argv[2], "big") == 0);
    int T;
    if (big) T = 1;
    else T = 20 + (int)(rng() % 31); // 20..50

    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        // empty line before each case
        printf("\n");

        int type = big ? 0 : (int)(rng() % 2); // 0: normal, 1: cyclic
        int n;
        if (big) {
            n = 1'000'000;
        } else {
            // Random size 0..8 for small tests
            n = (int)(rng() % 9);
            if (type == 1 && n < 3) n = 3 + (int)(rng() % 6); // 3..8
        }

        // Print header
        printf("%d %d\n", type, n);

        // Generate arrays
        vector<long long> a(n), b(n), c(n), d(n);
        for (int i = 0; i < n; ++i) {
            long long ai = (long long)(rng() % 19) - 9; // [-9,9]
            long long ci = (long long)(rng() % 19) - 9; // [-9,9]
            a[i] = ai;
            c[i] = ci;
            long long bi = llabs(ai) + llabs(ci) + 1 + (long long)(rng() % 4); // >=1
            b[i] = bi;
            long long di = (long long)(rng() % 19) - 9;
            d[i] = di;
        }

        // Helper lambda to print array if n>0
        auto printArray = [&](const vector<long long>& v) {
            if (n == 0) return;
            for (int i = 0; i < n; ++i) {
                printf("%lld", v[i]);
                if (i + 1 < n) printf(" ");
            }
            printf("\n");
        };

        printArray(a);
        printArray(b);
        printArray(c);
        printArray(d);
    }
    return 0;
}
