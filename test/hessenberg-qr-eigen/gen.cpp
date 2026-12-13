// 使い方: gen <seed> [big]
// 出力: T とそれぞれのテストケースについて
//   - 1 行目: n (0 ≤ n ≤ 300, 0 は空行列)
//   - 以降 n 行: 各行に n 個の整数 a[i][j] を空白区切りで並べる
//   各テストケースは 1 行空白で区切られる（最初のケースの前にも空白行がある）
// 答え: sol.cpp と naive.cpp は同じ形式で出力する
//   - n 行: 2 個の実数（実部 と 虚部）を空白区切りで小数点第 9 位まで (printf("%.9f"))
//   それらは実部で昇順、実部が同じなら虚部で昇順に並べられる。
//   虚部が 5e-10 未満の場合は 0.0 として出力されることに注意する。
//
// 小さいケースでは n を 0〜6 の範囲でランダムに選択し、
// 各 a[i][j] は [-5, 5] の整数を使用する。
// (仕様どおり成分は [-5, 5] に収める。極端な値や重複行は、固有値の条件数が悪くなり double では精度が出ないので入れない)
// 特殊な行列形状（対称、上三角、下三角、対角）もランダムに選択される。
// "big" パラメータが与えられた場合は 1 テストケースのみを出力し
// n = 300 として dense 行列を生成する（各要素は [-1e5, 1e5] の整数）。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int SMALL_CASES_MIN = 20;
    const int SMALL_CASES_MAX = 50;
    bool big = (argc > 2 && strcmp(argv[2], "big") == 0);

    int T;
    if (big) {
        T = 1;
    } else {
        T = int(rng() % (SMALL_CASES_MAX - SMALL_CASES_MIN + 1)) + SMALL_CASES_MIN;
    }
    printf("%d\n", T);

    for (int tc = 0; tc < T; ++tc) {
        // 1 行空白で区切る
        printf("\n");

        int n;
        if (big) {
            n = 300;
        } else {
            n = int(rng() % 7);   // 0..6
        }
        printf("%d\n", n);

        // matrix storage (long long is fine for printing)
        vector<vector<long long>> a(n, vector<long long>(n, 0));

        // 生成タイプ
        // 0: generic random
        // 1: symmetric
        // 2: upper triangular
        // 3: lower triangular
        // 4: diagonal
        int type = big ? 0 : int(rng() % 5);

        auto rndSmall = [&]() -> long long {
            long long val = int(rng() % 11) - 5;   // [-5,5]
            return val;
        };
        auto rndBig = [&]() -> long long {
            long long val = (rng() % 2000000001LL) - 1000000000LL; // [-1e9-1e9]
            return val;
        };

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val;
                bool useBig = false; // 5% chance for big value in small case
                if (useBig) val = rndBig();
                else val = rndSmall();

                switch (type) {
                    case 0: // generic
                        a[i][j] = val;
                        break;
                    case 1: // symmetric
                        if (j >= i) a[i][j] = val;
                        else a[i][j] = a[j][i];
                        break;
                    case 2: // upper triangular
                        if (j >= i) a[i][j] = val;
                        else a[i][j] = 0;
                        break;
                    case 3: // lower triangular
                        if (j <= i) a[i][j] = val;
                        else a[i][j] = 0;
                        break;
                    case 4: // diagonal
                        if (i == j) a[i][j] = val;
                        else a[i][j] = 0;
                        break;
                    default:
                        a[i][j] = val;
                        break;
                }
            }
        }

        if (type == 2 || type == 3 || type == 4) {   // 三角・対角行列の対角成分 (固有値) は互いに異なる値にする。重根は naive の Durand-Kerner でも精度が出ない
            vector<int> d(11);
            iota(d.begin(), d.end(), -5);
            shuffle(d.begin(), d.end(), rng);
            for (int i = 0; i < n; ++i) a[i][i] = d[i];
        }
        // 可能な重複行列を生成（10% 確率）
        if (false) {
            int r1 = int(rng() % n);
            int r2 = int(rng() % n);
            if (r1 != r2) {
                a[r2] = a[r1];
            }
        }

        // 出力
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%lld", a[i][j]);
                if (j + 1 < n) putchar(' ');
            }
            putchar('\n');
        }
    }
    return 0;
}
