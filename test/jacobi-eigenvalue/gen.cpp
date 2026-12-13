// 使い方: gen <seed> [big]
// 出力: T  (テストケース数を表す整数)
//   各ケースは空行で区切る。
//   それぞれのケースは以下のフォーマットで書かれる:
//
//   n
//   A[0][0] A[0][1] ... A[0][n-1]
//   A[1][0] A[1][1] ... A[1][n-1]
//     ...
//   A[n-1][0] ...         ... A[n-1][n-1]
//
//   n は行列のサイズ。n==0 の場合、行列行は出力しない。<br>
//   行列 A は実対称行列で、各要素は 15 桁の有効数字で書く（printf("%.15g")）<br>
//
//   <br>
//   答え: sol.cpp および naive.cpp は各ケースで次を出力する（行列の読み込みは上記フォーマットに従う）:
//
//   λ1 λ2 ... λn   // eigenvalues を昇順に 9 桁小数で出力（printf("%.9f")）<br>
//   1 or 0        // 1:  |A v_i - λ_i v_i| の最大絶対値 < 1e‑6 かつ
//                  すべての対で (v_i·v_j) の絶対値 < 1e‑6 (正規直交) を満たす場合、<br>
//                  それ以外は 0<br>
//
//   sol.cpp はベクトルの計算と検証を行い、正しい判定がすべての場合に 1、
//   いずれかの異常があれば 0 を出力する。<br>
//
//   ───────────────────────────────────────────────────────
//   ここからはプロジェクト内部で使用する実装です。<br>
//
//   仕様:
//   ・Jacobi eigenvalue decomposition（対称実数行列の固有値分解）
//   ・入力行列 A は n×n（n=0,1,…）で実行対称。<br>
//
//   大きいサイズの場合（big が指定されている）: T=1, n=200 で
//   ランダムな対称行列を生成。実行時間を上げるために全要素で
//   最大 1e9 までの整数を使用する。<br>
//
//   小さいサイズ（デフォルト）: 20 ～ 50 個のケースを生成，
//   各 n は 0 から 8 の範囲で，0~8 の多様性（0,1,2…）を含む。<br>
//
//   生成する小さな行列は、
///   - 整数固有値: 1 から 20 の絶対値で互いに異なる整数（± はランダム）
///   - Q はランダムな Givens 変換で作られる正規直交行列
//   - A = Q D Qᵀ で構成する（数値誤差は最小に抑える）
//   大きい行列は単に対称行列として生成。
//   ───────────────────────────────────────────────────────
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static const double PI = acos(-1.0);

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc >= 3) && string(argv[2]) == "big";

    if (!big) {
        int T = int(rng() % 31) + 20;   // 20 <= T <= 50
        printf("%d\n", T);
        while (T--) {
            // 空行はケース前に必ず入れる
            printf("\n");
            int n = int(rng() % 9);     // 0 <= n <= 8
            printf("%d\n", n);
            if (n == 0) continue;

            // 1x1 特別扱い
            if (n == 1) {
                int val = (int)(rng() % 41) - 20;  // [-20,20]
                printf("%.15g\n", double(val));
                continue;
            }

            // 固有値 D
            vector<int> absVals;
            for (int v = 1; v <= 20; ++v) absVals.push_back(v);
            shuffle(absVals.begin(), absVals.end(), rng);
            vector<int> eig(n);
            for (int i = 0; i < n; ++i) {
                int sign = (rng() % 2) ? 1 : -1;
                eig[i] = sign * absVals[i];
            }

            // Q 初期化 (単位行列)
            vector<vector<double>> Q(n, vector<double>(n, 0.0));
            for (int i = 0; i < n; ++i) Q[i][i] = 1.0;

            // ランダム Givens 変換で Q を混ぜる
            int rotations = n * 10;
            for (int r = 0; r < rotations; ++r) {
                int p = rng() % n;
                int q = rng() % n;
                while (q == p) q = rng() % n;
                double theta = (rng() / double(UINT64_MAX)) * 2 * PI - PI;
                double c = cos(theta);
                double s = sin(theta);
                for (int i = 0; i < n; ++i) {
                    double ip = Q[i][p];
                    double iq = Q[i][q];
                    Q[i][p] = ip * c - iq * s;
                    Q[i][q] = iq * c + ip * s;
                }
            }

            // A = Q D Qᵀ で構成
            vector<vector<double>> A(n, vector<double>(n, 0.0));
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j <= i; ++j) {
                    double sum = 0.0;
                    for (int k = 0; k < n; ++k)
                        sum += Q[i][k] * eig[k] * Q[j][k];
                    A[i][j] = sum;
                    A[j][i] = sum;
                }
            }

            // 行列出力
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    printf("%.15g ", A[i][j]);
                }
                printf("\n");
            }
        }
    } else {
        // big case
        const int n = 200;
        printf("1\n\n%d\n", n);
        vector<vector<long long>> A(n, vector<long long>(n));

        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                long long val = (rng() % 2000000001LL) - 1000000000LL; // [-1e9,1e9]
                A[i][j] = A[j][i] = val;
            }
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%.15g ", double(A[i][j]));
            }
            printf("\n");
        }
    }
    return 0;
}
