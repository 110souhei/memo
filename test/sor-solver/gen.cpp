// 使い方: gen <seed> [big]
// 出力: <the input this program prints, line by line, with the meaning of every value>
//   - 最初に T を出力 (テストケース数)
//   - 各ケースの前に空行を1行出力 (cin は空白をスキップするため)
//   - 各ケースは以下の形式
//       n                     (1 ≤ n ≤ 8 もしくは n = 2000 のとき big)
//       A11 A12 … A1n         (n行 n列の実数マトリクス, 行ごとに1行)
//       A21 A22 … A2n
//       ...
//       An1 An2 … Ann
//       b1  b2 … bn          (右辺ベクトル, 1行)
//   - すべての値は整数で出力される が、sol.cpp では double として読み込む
//   - 小さなケースでは n には 1〜8 の範囲の整数をランダムに決定
//     大きいケース（big 付き）は n = 2000 を固定し、密行列を生成する
//   - 行列 A は必ず「対角優位」であるように生成
//     (各行 i の対角成分 Ai,i はオフ対角成分の絶対値総和より
//      1〜5 のランダム整数を足したものの符号をランクルに取った値)
//  答え: sol.cpp と naive.cpp が各ケースに対し、次の3行を出力する
//   1. sor(A,b,omega=1.0) の解 (9桁小数)
//   2. sor(A,b,omega=0.8) の解 (9桁小数)
//   3. jacobi_iteration(A,b) の解 (9桁小数)
// sol.cpp は数値が期待される正確さで収束しているか確認し、
// naive.cpp は部分ピボット付きガウス消去（long double）により得られた真解と比較する。
// それ以外に入力と出力が一致すれば OK になる。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(stoll(argv[1]));
    bool big = (argc > 2 && strcmp(argv[2], "big") == 0);

    int T;
    if (big) T = 1;
    else T = 20 + static_cast<int>(rng() % 31);      // 20…50

    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        // 空行を出力
        printf("\n");

        int n;
        vector<vector<long long>> A;
        vector<long long> b;

        if (big) {
            n = 2000;
            A.assign(n, vector<long long>(n));
            b.assign(n, 0);
        } else {
            n = 1 + static_cast<int>(rng() % 8);   // 1…8
            A.assign(n, vector<long long>(n));
            b.assign(n, 0);
        }

        // 行列サイズ n を出力
        printf("%d\n", n);

        for (int i = 0; i < n; ++i) {
            long long sum_abs = 0;
            for (int j = 0; j < n; ++j) {
                if (j == i) continue;
                long long val = static_cast<long long>(rng() % 21) - 10; // [-10,10]
                A[i][j] = val;
                sum_abs += llabs(val);
            }
            long long delta = 1 + static_cast<long long>(rng() % 5);      // 1…5
            long long diag = sum_abs + delta;
            if (rng() % 2) diag = -diag;                  // ランダムに符号
            A[i][i] = diag;
            b[i] = static_cast<long long>(rng() % 21) - 10;   // [-10,10]
        }

        // 行列 A を行ごとに出力
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%lld%c", A[i][j], (j + 1 == n ? '\n' : ' '));
            }
        }
        // ベクトル b
        for (int i = 0; i < n; ++i) {
            printf("%lld%c", b[i], (i + 1 == n ? '\n' : ' '));
        }
    }
    return 0;
}
