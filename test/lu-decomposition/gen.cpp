// 使い方: gen <seed> [big]
// 出力:
//   第1行: T（テストケース数）
//   各ケース（1〜T）:
//     空行（区切り）
//     行1: n（行列のサイズ）
//     行2〜n+1: 行列 a の各行（n 個の整数）
//     行n+2: ベクトル b（n 個の整数）
// 答え:
//   各ケース（1〜T）:
//     行1: det_sign (整数) と log_abs_det (小数点9桁) を空白で区切って出力
//     行2: 解ベクトル x の n 個の実数を小数点9桁で空白区切りで出力
//     行3〜n+2: 逆行列の各行を小数点9桁で空白区切りで出力

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        int T = 1;
        printf("%d\n", T);
        printf("\n");
        int n = 500;
        vector<vector<long long>> a(n, vector<long long>(n));
        // fill off–diagonal entries
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (i != j)
                    a[i][j] = -9 + (rng() % 19); // [-9,9]
        // make the matrix diagonally dominant
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            for (int j = 0; j < n; ++j) if (i != j) sum += llabs(a[i][j]);
            a[i][i] = sum + 1 + (rng() % 6); // diagonal > sum of absolutes
        }
        // right‑hand side vector
        vector<long long> b(n);
        for (int i = 0; i < n; ++i) b[i] = -9 + (rng() % 19);

        // output case
        printf("%d\n", n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%lld", a[i][j]);
                if (j + 1 < n) putchar(' ');
            }
            putchar('\n');
        }
        for (int i = 0; i < n; ++i) {
            printf("%lld", b[i]);
            if (i + 1 < n) putchar(' ');
        }
        putchar('\n');
    } else {
        int T = 20 + (rng() % 31); // 20–50 cases
        printf("%d\n", T);
        for (int tc = 0; tc < T; ++tc) {
            printf("\n");
            int n = 1 + (rng() % 8); // 1–8
            vector<vector<long long>> a(n, vector<long long>(n));
            // fill off–diagonal entries
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (i != j)
                        a[i][j] = -9 + (rng() % 19); // [-9,9]
            // make the matrix diagonally dominant
            for (int i = 0; i < n; ++i) {
                long long sum = 0;
                for (int j = 0; j < n; ++j) if (i != j) sum += llabs(a[i][j]);
                a[i][i] = sum + 1 + (rng() % 6);
            }
            // right‑hand side vector
            vector<long long> b(n);
            for (int i = 0; i < n; ++i) b[i] = -9 + (rng() % 19);

            printf("%d\n", n);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    printf("%lld", a[i][j]);
                    if (j + 1 < n) putchar(' ');
                }
                putchar('\n');
            }
            for (int i = 0; i < n; ++i) {
                printf("%lld", b[i]);
                if (i + 1 < n) putchar(' ');
            }
            putchar('\n');
        }
    }
    return 0;
}
