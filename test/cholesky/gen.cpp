// 使い方: gen <seed> [big]
//
// 出力:
//   1 行目にテストケース数 T を出力します。big オプションが無い場合は 20〜50 のランダム整数を生成します。big がある場合は T＝1 で N＝500 の行列とベクトルのみを出力します。
//   各テストケースは空行で区切られ、以下の順序でデータが並びます。空行は単一行の空白行です。ケース内に空行はありません。  
//     n                           (行列のサイズ、1≦n≦8 でよい)
//     n 行 × n 列の整数値        (行列要素は -10 以上 10 以下の整数とします)
//     b のベクトル (長さ n)      (1 行に空白区切りで整数値)
//   big オプションがある場合は n=500、行列は対角 1、オフ対角 0、ベクトルは -10 以上 10 以下の乱数とします。
//   すべての整数は 10 進で出力し、整数間は単一空白で区切ります。行の末尾には改行を付けます。
//
// 答え（sol.cpp と naive.cpp が出力するもの）:
//   各テストケースについて、以下の 3 行を出力します。  
//     1 行目: ok（0 または 1）. 0 は正定値でないことを意味します。正定値でない場合は残り 2 行は無視されます。  
//     2 行目: log_det（9 桁小数点）。正定値なら 2 × Σ log L[i][i]、正定値でないなら文字列 "-inf" を出力します。  
//     3 行目: 解ベクトル x の各要素を 9 桁小数点で空白区切り。正定値でない場合はすべて 0.000000000 とします。  
//   例:
//     1
//     0.000000000
//     1.000000000 2.000000000 3.000000000 ...
//   sol.cpp は Cholesky ライブラリを使用し、naive.cpp はシルベスター判定＋クレマの規則で計算します。  
//   出力は全て double 型で 9 桁小数点までです。
//
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        int T = 1;
        printf("%d\n", T);
        // big case: n = 500, identity matrix
        int n = 500;
        printf("\n");
        printf("%d\n", n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int val = (i == j) ? 1 : 0;
                printf("%d ", val);
            }
            printf("\n");
        }
        // random vector b
        for (int i = 0; i < n; ++i) {
            int val = int(rng() % 21) - 10; // -10 .. 10
            printf("%d%s", val, (i + 1 == n) ? "\n" : " ");
        }
    } else {
        int T = 20 + int(rng() % 31); // 20 .. 50
        printf("%d\n", T);
        for (int tc = 0; tc < T; ++tc) {
            printf("\n");
            int n = 1 + int(rng() % 8); // 1 .. 8
            printf("%d\n", n);
            // Decide positive definite or not
            bool pos = (rng() % 10 < 7); // 70% positive definite
            vector<vector<long long>> B(n, vector<long long>(n));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    B[i][j] = int(rng() % 7) - 3; // -3 .. 3
            vector<vector<double>> A(n, vector<double>(n, 0.0));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    double sum = 0.0;
                    for (int k = 0; k < n; ++k)
                        sum += B[i][k] * B[j][k];
                    if (pos) sum += 1.0; else sum -= 1.0;
                    A[i][j] = sum;
                }
            if (!pos) {
                // force a negative pivot to ensure not positive definite
                A[0][0] = -1.0;
            }
            // Print matrix
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    long long val = llround(A[i][j]);
                    printf("%lld ", val);
                }
                printf("\n");
            }
            // Random vector b
            for (int i = 0; i < n; ++i) {
                int val = int(rng() % 21) - 10; // -10 .. 10
                printf("%d%s", val, (i + 1 == n) ? "\n" : " ");
            }
        }
    }
    return 0;
}
