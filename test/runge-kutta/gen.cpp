// 使い方: gen <seed>
// 出力: 
//  1 行目はテストケース数 T (20〜50)。
//  各テストケースは次の形式で書かれ、各ケースの前に空行が入る（最初のケースの前も空行）:
//     n               (1〜3)
//     n 行 × n 列の整数 M[i][j]  (-2〜2)
//     1 行: 状態ベクトル y0[i]  (-3〜3)
//     1 行: t1  (0.01〜2.00, 小数第二位まで)
//  ここで n は線形 ODE 系 𝑦′ = M 𝑦 の次元、M は実数項を整数に限定した係数行列、t0 は固定で 0、
//  y0 は初期状態、t1 は積分終了時刻。  
// 答え:  
//  sol.cpp と naive.cpp はそれぞれ同じ入力を読み込み、下記の出力を行う:
//   1 行目: rk4 で 4000 ステップ走らせた結果ベクトル (n 要素)
//   2 行目: rk45 でデフォルト tol を使った結果ベクトル (n 要素)
//  それぞれのベクトルは要素ごとに 9 桁小数点以下で出力し、空白で区切る。  
//  例:  n=2 なら 1 行目に "0.123456789 -1.234567890"、2 行目に同様。  
//   すべてのケースで sol と naive が同一の数値列になることを検証する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20 + rng() % 31;          // 20 .. 50
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n");                 // blank line before each case

        int n = 1 + rng() % 3;        // 1 .. 3
        printf("%d\n", n);

        // Build matrix M
        vector<vector<int>> M(n, vector<int>(n));
        // With some probability create special patterns
        int pattern = rng() % 5; // 0: random, 1: zero, 2: identity, 3: all -1, 4: all 1
        if (pattern == 0) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    M[i][j] = -2 + int(rng() % 5); // -2 .. 2
        } else if (pattern == 1) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    M[i][j] = 0;
        } else if (pattern == 2) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    M[i][j] = (i == j) ? 1 : 0;
        } else if (pattern == 3) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    M[i][j] = -1;
        } else if (pattern == 4) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    M[i][j] = 1;
        }

        // print matrix
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%d", M[i][j]);
                if (j + 1 < n) printf(" ");
            }
            printf("\n");
        }

        // initial vector y0
        for (int i = 0; i < n; ++i) {
            int val = -3 + int(rng() % 7); // -3 .. 3
            printf("%d", val);
            if (i + 1 < n) printf(" ");
        }
        printf("\n");

        // time t1 in (0,2], two decimals
        int t1_int = 1 + int(rng() % 200); // 1 .. 200
        double t1 = t1_int / 100.0;
        printf("%.2f\n", t1);
    }
    return 0;
}
