// 使い方: gen <seed> [big]
// 出力: T 個のテストケース。各ケースの先頭に空行。
// 1 行目:  N Q          (N: 点の数, Q: クエリ数)
// 2 行目:  x_0 x_1 ... x_{N-1}    (整数, -20..20, ただし厳密に増加)
// 3 行目:  y_0 y_1 ... y_{N-1}    (整数, -10..10)
// 次 Q 行:  t_i              (実数, -25.00..25.00, 2 桁まで，二桁表示)
// 大規模テスト (「big」オプション) では T=1, N=Q=200000。x は 1,2,…,N, y は -1000..1000, t は -2000..2000（2 桁表示）
// 答え: 各クエリに対し 2 値を出力。1 行目にシェイプ値、1 行目に導関数。両方とも小数点以下 9 桁で固定小数点形式。
//   例: printf("%.9f %.9f\\n", value, derivative);
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        const int N = 200000;
        const int Q = 200000;
        printf("1\n\n");
        printf("%d %d\n", N, Q);
        // x_i = 1 .. N
        for (int i = 0; i < N; ++i) {
            if (i) printf(" ");
            printf("%d", i + 1);
        }
        printf("\n");
        // y_i random [-1000,1000]
        for (int i = 0; i < N; ++i) {
            if (i) printf(" ");
            printf("%d", int(rng() % 2001) - 1000);
        }
        printf("\n");
        uniform_real_distribution<double> dist(-2000.0, 2000.0);
        for (int i = 0; i < Q; ++i) {
            printf("%.2f\n", dist(rng));
        }
        return 0;
    }

    const int T = 30;
    printf("%d\n", T);
    uniform_int_distribution<int> distN(2, 8);     // N in [2,8]
    uniform_int_distribution<int> distQ(1, 15);    // Q in [1,15]
    uniform_int_distribution<int> distVal(-10, 10);
    uniform_real_distribution<double> distT(-25.0, 25.0);

    // prepare pool of possible x values [-20,20]
    vector<int> pool(41);
    iota(pool.begin(), pool.end(), -20);

    for (int tc = 0; tc < T; ++tc) {
        printf("\n");

        int N = distN(rng);
        int Q = distQ(rng);

        // distinct increasing x
        shuffle(pool.begin(), pool.end(), rng);
        vector<int> xs(N);
        for (int i = 0; i < N; ++i) xs[i] = pool[i];
        sort(xs.begin(), xs.end());

        // y values
        vector<int> ys(N);
        for (int i = 0; i < N; ++i) ys[i] = distVal(rng);

        // output case
        printf("%d %d\n", N, Q);
        for (int i = 0; i < N; ++i) {
            if (i) printf(" ");
            printf("%d", xs[i]);
        }
        printf("\n");
        for (int i = 0; i < N; ++i) {
            if (i) printf(" ");
            printf("%d", ys[i]);
        }
        printf("\n");
        for (int i = 0; i < Q; ++i) {
            printf("%.2f\n", distT(rng));
        }
    }
    return 0;
}
