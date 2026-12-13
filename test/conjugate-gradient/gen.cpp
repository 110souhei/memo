// 使い方: gen <seed> [big]
// 出力: T / 各ケースごとに以下のフォーマット
//   n k
//   (k 行) i j v          // i, j は 0-indexed, v は double (整数または小数)
//   b0 b1 ... b{n-1}      // ベクトル b の長さ n
//   最初に T が出力され、各ケースの前には空行が入る (cin は空白をスキップ)
//   n = 0 なら k = 0 で、b 行は空行
// 答え: sol.cpp と naive.cpp は各ケースに対し、CG 解ベクトル x を 9 桁小数で空白区切りで出力
//   1 行目に x0 x1 ... x{n-1}（n=0 なら空行）
//   (CG は一意に決まるので追加の指示は不要)
// テストは n ≤ 8 の小テストと、n = 10^5 で 5×10^5 条項を含む 1 つの大テストを含む

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        // 大きいケース
        const int n = 100000;
        const long long diagVal = 5000000001LL;   // > 4*1e9
        const long long offVal = 1000000000LL;    // |val| = 1e9
        const int edges1 = n - 1;  // (i,i+1)
        const int edges2 = n - 2;  // (i,i+2)
        const long long k = n + 2LL * (edges1 + edges2); // total entries
        printf("1\n\n");
        printf("%d %lld\n", n, k);
        // diagonal entries
        for (int i = 0; i < n; ++i) {
            printf("%d %d %lld\n", i, i, diagVal);
        }
        // edges (i,i+1)
        for (int i = 0; i < edges1; ++i) {
            int j = i + 1;
            printf("%d %d %lld\n", i, j, offVal);
            printf("%d %d %lld\n", j, i, offVal);
        }
        // edges (i,i+2)
        for (int i = 0; i < edges2; ++i) {
            int j = i + 2;
            printf("%d %d %lld\n", i, j, offVal);
            printf("%d %d %lld\n", j, i, offVal);
        }
        // b vector: all zeros
        for (int i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("0");
        }
        printf("\n");
        return 0;
    }

    // 小テスト
    int T = 20 + rng() % 31;   // 20〜50
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n");
        // 10% のケースは n=0
        int n;
        if (rng() % 10 == 0) {
            n = 0;
        } else {
            n = 1 + rng() % 8;   // 1〜8
        }

        vector<double> row_sum(n, 0.0);
        struct Edge {int i,j; double v;};
        vector<Edge> offs;
        if (n > 0) {
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j) {
                    if (rng() % 2 == 0) continue; // include with 50%
                    double v = (int)(rng() % 7) - 3; // -3 .. 3
                    if (rng() % 20 == 0) v = (rng() % 2 ? 1e9 : -1e9); // extreme ±1e9
                    offs.push_back({i, j, v});
                    row_sum[i] += fabs(v);
                    row_sum[j] += fabs(v);
                    // duplicate some
                    if (rng() % 10 == 0) {
                        offs.push_back({i, j, v});
                        row_sum[i] += fabs(v);
                        row_sum[j] += fabs(v);
                    }
                }
        }

        long long k = n; // diag entries
        k += 2LL * offs.size();
        printf("%d %lld\n", n, k);
        // diagonal entries
        for (int i = 0; i < n; ++i) {
            double diag = row_sum[i] + 1.0; // strictly dominant
            printf("%d %d %.9f\n", i, i, diag);
        }
        // off diagonals
        for (auto &e : offs) {
            printf("%d %d %.9f\n", e.i, e.j, e.v);
            printf("%d %d %.9f\n", e.j, e.i, e.v);
        }

        // b vector
        if (n > 0) {
            for (int i = 0; i < n; ++i) {
                if (i) printf(" ");
                int bv = rng() % 11; // 0..10
                printf("%d", bv);
            }
        }
        printf("\n");
    }

    return 0;
}
