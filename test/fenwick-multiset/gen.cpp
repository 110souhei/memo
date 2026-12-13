// 使い方: gen <seed> [big]
// 出力: 1 行目に T (20-50) を出力し、
// 次に各テストケースを空行で区切りながら出力。
// テストケースの形式:
//   <n> <q>
//   <t> <x>   (q 行)
// <t> は操作コード: 0 insert x, 1 erase x, 2 count x,
// 3 rank x, 4 kth k, 5 size (x は無視される)
// x,k は 0..n-1（または size で無視）
//
// 答え: sol.cpp と naive.cpp は各
//   t が 2,3,4,5 のときは1行ずつ出力。
//
// もし第2引数が "big" の場合は
//   T=1, n=1e6, q=1e6 を出力し、各操作を
//   0:n-1, 1:n-1, 2:n-1, 3:n-1, 4:ランダム k, 5:0 で
//   1〜6 を順に繰り返す。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        int T = 1;
        printf("%d\n", T);
        // empty line before case
        printf("\n");
        const int n = 1000000;
        const int q = 1000000;
        printf("%d %d\n", n, q);
        for (int i = 0; i < q; ++i) {
            int t = i % 6;          // cycle through 0..5
            int x;
            if (t == 4) {           // kth
                x = rng() % q;     // random k
            } else if (t == 5) {
                x = 0;             // dummy for size
            } else {
                x = n - 1;         // use maximum value
            }
            printf("%d %d\n", t, x);
        }
        return 0;
    }

    int T = rng() % 31 + 20;  // 20 .. 50
    printf("%d\n", T);
    for (int caseIdx = 0; caseIdx < T; ++caseIdx) {
        printf("\n");  // empty line before each case

        int n = rng() % 8 + 1;                     // 1 .. 8
        int q = rng() % 8 + 1;                     // 1 .. 8
        printf("%d %d\n", n, q);

        for (int i = 0; i < q; ++i) {
            int t = rng() % 6;                     // 0 .. 5
            int x;
            if (t == 4) {                          // kth
                x = rng() % (q + 5);               // random k up to q+4
            } else if (t == 5) {
                x = 0;                             // dummy for size
            } else {
                x = rng() % n;                     // values in [0, n)
            }
            printf("%d %d\n", t, x);
        }
    }
    return 0;
}
