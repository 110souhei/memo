// 使い方: gen <seed> [big]
// 出力: T / 各ケース「n q / k / k 個の 1 の位置 / q 行のクエリ」
//
// n q          … ビット数とクエリ数
// k            … 0 以上 n 以下の 1 のビット数
// （次の行に k 個の 0-indexed 位置が空白で区切られて続く）
// q 行のクエリ
//   G i         … get(i)
//   R1 r        … rank1(r)
//   R0 r        … rank0(r)
//   S1 k        … select1(k)
//   S0 k        … select0(k)
//   i は 0 以上 n-1
//   r は 0 以上 n
//   k は -1 以上 (負値は -1 の結果を返すように設計)
//   k は 0 以上 (有効な 1/0 の個数以外の値も可能)
//
// 答え: 各クエリに対して sol.cpp と naive.cpp はそれぞれ
//   G: 0 か 1 を出力
//   R1,R0: 0 以上の整数を出力
//   S1,S0: 0 以上の整数（位置）か -1 を出力
// クエリごとに 1 行ずつ答えを出力し、入力のクエリ順で並べる。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    if (argc > 2 && string(argv[2]) == "big") {
        // Big test case: N=1e7 bits, Q=1e6 queries
        const int n = 1'0000'000;
        const int q = 1'0000'000;
        printf("1\n");            // T = 1
        printf("\n");            // empty line before the case
        printf("%d %d\n", n, q);
        // All bits set to 1
        printf("%d\n", n);
        for (int i = 0; i < n; ++i) {
            printf("%d ", i);
        }
        printf("\n");
        // Generate queries: cycle through all types
        for (int i = 0; i < q; ++i) {
            int t = i % 5;
            if (t == 0) {                 // G
                printf("G %d\n", n - 1);
            } else if (t == 1) {           // R1
                printf("R1 %d\n", n - 1);
            } else if (t == 2) {           // R0
                printf("R0 %d\n", n - 1);
            } else if (t == 3) {           // S1
                printf("S1 %d\n", n - 1);
            } else {                       // S0 (no zeros, expect -1)
                printf("S0 %d\n", 0);
            }
        }
    } else {
        // Small random test cases
        int T = 20 + rng() % 31;          // 20 ~ 50
        printf("%d\n", T);
        while (T--) {
            int n = 1 + rng() % 8;        // 1 ~ 8 bits
            int q = 1 + rng() % 20;       // 1 ~ 20 queries
            printf("\n");                 // empty line before each case
            printf("%d %d\n", n, q);
            // Random set of 1 bits
            int k = rng() % (n + 1);      // 0 ~ n
            printf("%d\n", k);
            vector<int> idx(n);
            iota(idx.begin(), idx.end(), 0);
            shuffle(idx.begin(), idx.end(), rng);
            for (int i = 0; i < k; ++i) {
                printf("%d ", idx[i]);
            }
            printf("\n");
            // Random queries
            for (int i = 0; i < q; ++i) {
                int type = rng() % 5;     // 0: G, 1: R1, 2: R0, 3: S1, 4: S0
                if (type == 0) {          // G
                    int pos = rng() % n;
                    printf("G %d\n", pos);
                } else if (type == 1) {   // R1
                    int r = rng() % (n + 1);
                    printf("R1 %d\n", r);
                } else if (type == 2) {   // R0
                    int r = rng() % (n + 1);
                    printf("R0 %d\n", r);
                } else if (type == 3) {   // S1
                    int kk = (int)(rng() % (n + 3)) - 1;  // -1 ~ n+1
                    printf("S1 %d\n", kk);
                } else {                  // S0
                    int kk = (int)(rng() % (n + 3)) - 1;
                    printf("S0 %d\n", kk);
                }
            }
        }
    }
    return 0;
}
