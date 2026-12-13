// 使い方: gen <seed> [big]
// 出力: T とそれぞれのテストケースについて
//   - 1 行: m n   (m 行, n 列の実数行列 A,   m ≥ n, 1 ≤ n ≤ m)
//   - m 行: 各行に n 個の整数 a[i][j] が空白区切りで並び、
//               ただし i < n のとき a[i][i] には 12 が加算される。
//   - 1 行: b[i] (i = 0 … m-1) の m 個の整数が空白区切りで並ぶ。これは
//               最小二乗問題 Ax = b の b ベクトル。
// 各テストケースは 1 行空白で区切られる（最初のケースの前も空白行がある）
// 答え: sol.cpp と naive.cpp は同じ形式で出力する
//   - 1 行目: n 個の実数 x[0] … x[n-1] を小数点第 9 位まで（printf("%.9f")）で空白区切り
//   - 2 行目: n 個の実数 |R[i][i]| を同じく小数点第 9 位までで空白区切り
//   ここで R は Householder QR 分解により得られる上三角行列
//
// 小さいケースでは m, n を 1〜6 の範囲でランダムに選択し、
// 値は -5〜5 の整数に 12 を加えた対角以外の値を使用する
// "big" パラメータが与えられた場合は 1 テストケースのみを出力し
// m = 1000, n = 300 とする（最大サイズ）。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int SMALL_CASES_MIN = 20;
    const int SMALL_CASES_MAX = 50;
    bool big = (argc > 2 && strcmp(argv[2], "big") == 0);

    if (big) {
        int T = 1;
        int m = 1000, n = 300;
        printf("%d\n", T);
        printf("\n");
        printf("%d %d\n", m, n);
        // generate matrix
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val = (rng() % 21) - 10; // [-10,10]
                if (i == j && i < n) val += 12;
                printf("%lld", val);
                if (j + 1 == n) putchar('\n');
                else putchar(' ');
            }
        }
        // generate vector b
        for (int i = 0; i < m; ++i) {
            long long val = (rng() % 21) - 10;
            printf("%lld", val);
            if (i + 1 == m) putchar('\n');
            else putchar(' ');
        }
        return 0;
    }

    int T = rng() % (SMALL_CASES_MAX - SMALL_CASES_MIN + 1) + SMALL_CASES_MIN;
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n");
        // choose dimensions
        int m = rng() % 6 + 1;           // 1..6
        int n = rng() % m + 1;           // 1..m
        printf("%d %d\n", m, n);
        // generate matrix A
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val = (rng() % 11) - 5; // [-5,5]
                if (i == j && i < n) val += 12;   // ensure full rank
                printf("%lld", val);
                if (j + 1 == n) putchar('\n');
                else putchar(' ');
            }
        }
        // generate vector b
        for (int i = 0; i < m; ++i) {
            long long val = (rng() % 11) - 5; // [-5,5]
            printf("%lld", val);
            if (i + 1 == m) putchar('\n');
            else putchar(' ');
        }
    }
    return 0;
}
