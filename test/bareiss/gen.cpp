// 使い方: gen <seed>
// 出力: 第1行にテストケース数T（20〜50）
// その後T個のケースを空行で区切って出力する。  
// 各ケースは以下のフォーマットをとる。  
// ──────────────────────────────────────
// 0 n             (determinant: n×n 行列、n = 0〜7)
// 1 n m            (rank: n×m 行列、n,m = 0〜7)
// n 行 (または n 行 m 列) の整数 (−9〜9) で構成。  
// n = 0 の場合は行列データは省略される。  
//  
// 答え: 各ケースに対し 1 行だけ出力する。  
//  - det ケース: 行列式の値 (long long)。  
//  - rank ケース: 行列の階数 (int)。  
// 例:  
// 0 2          // determinant: 2×2 行列  
// 1 -2         // first row  
// 3 0          // second row  
// （回答: 行列式の値が 2 行目を出力）  
//  
// sol.cpp と naive.cpp はこのフォーマットで入力を読み取り、  
// それぞれ `bareiss_det` と `bareiss_rank` の結果を上記の通り  
// 行ごとに出力する。  

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    uniform_int_distribution<int> opDist(0, 1);
    uniform_int_distribution<int> szDist(0, 7);
    uniform_int_distribution<int> valDist(-9, 9);
    uniform_int_distribution<int> probDist(0, 99);

    int T = int(rng() % 31 + 20); // 20〜50
    printf("%d\n", T);
    while (T--) {
        printf("\n"); // 空行

        int op = opDist(rng); // 0: det, 1: rank
        if (op == 0) {
            int n = szDist(rng); // 0〜7
            printf("0 %d\n", n);
            vector<vector<long long>> a(n, vector<long long>(n));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    a[i][j] = valDist(rng);

            // 10% 確率で隣接行をコピーして列挙性ゼロを作る
            if (n >= 2 && probDist(rng) < 10) {
                int r = rng() % (n - 1);
                a[r + 1] = a[r];
            }

            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    printf("%lld", a[i][j]);
                    if (j + 1 != n) putchar(' ');
                }
                putchar('\n');
            }
        } else {
            int n = szDist(rng);   // 0〜7
            int m = szDist(rng);   // 0〜7
            printf("1 %d %d\n", n, m);
            vector<vector<long long>> a(n, vector<long long>(m));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j)
                    a[i][j] = valDist(rng);

            // 10% 確率で列を複製して零列を作る（ランダムに消去）
            if (m >= 2 && probDist(rng) < 10) {
                int c = rng() % (m - 1);
                for (int i = 0; i < n; ++i)
                    a[i][c + 1] = a[i][c];
            }

            // 10% 確率で行を複製して列挙性ゼロを作る
            if (n >= 2 && probDist(rng) < 10) {
                int r = rng() % (n - 1);
                a[r + 1] = a[r];
            }

            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < m; ++j) {
                    printf("%lld", a[i][j]);
                    if (j + 1 != m) putchar(' ');
                }
                putchar('\n');
            }
        }
    }
    return 0;
}
