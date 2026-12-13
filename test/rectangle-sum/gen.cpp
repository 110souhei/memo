// 使い方： gen <seed> [big]
// 出力:
//   1 行目にテストケース数 T (20〜50 もしくは 1) を出力
//   各テストケースは空行で区切って、次のフォーマットで出力する
//      N Q                // 点の数 N とクエリの数 Q
//      (N 行)  x y w     // 0 ≤ x, y ≤ 10⁹（小テストでは 0〜10）
//      (Q 行)  l d r u   // 0 ≤ l < r ≤ 10⁹, 0 ≤ d < u ≤ 10⁹
//   この空行はケースの前だけに存在し、ケース内部には入れない。
//   すべての数は 64bit 整数で扱う（std::long long）
//
// 答え:
//   各ケースについて、クエリを入力順に並べたときに長方形内にある点の w の総和を
//   1 行ずつ出力する。すなわち、l ≤ x < r かつ d ≤ y < u を満たす点の w の合計
//   をその行に出力する。結果は 64bit の範囲内に収まる。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) {
        return lo + (rng() % (hi - lo + 1));
    };

    if (argc > 2 && string(argv[2]) == "big") {
        const int N = 200000, Q = 200000;
        const long long MAXC = 1000000000LL;
        printf("1\n");
        printf("\n");
        printf("%d %d\n", N, Q);
        // generate points
        for (int i = 0; i < N; ++i) {
            long long x = rnd(0, MAXC - 1);
            long long y = rnd(0, MAXC - 1);
            long long w = rnd(-1000000000000LL, 1000000000000LL);
            printf("%lld %lld %lld\n", x, y, w);
        }
        // generate queries
        for (int i = 0; i < Q; ++i) {
            long long l = rnd(0, MAXC - 2);
            long long r = rnd(l + 1, MAXC);
            long long d = rnd(0, MAXC - 2);
            long long u = rnd(d + 1, MAXC);
            // occasionally make full-range query
            if (rng() % 10 == 0) {
                l = 0; d = 0; r = MAXC; u = MAXC;
            }
            printf("%lld %lld %lld %lld\n", l, d, r, u);
        }
        return 0;
    }

    int T = 20 + (rng() % 11); // 20〜30
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n");
        int N, Q;
        if (tc == 0) { // empty case
            N = 0; Q = 0;
        } else if (tc == 1) { // duplicate points case
            N = 4;
            Q = 2;
        } else if (tc == 2) { // full-range query case
            N = 5;
            Q = 1;
        } else { // normal random small case
            N = rnd(0, 8);
            Q = rnd(0, 8);
        }

        printf("%d %d\n", N, Q);
        // points
        if (tc == 1) { // duplicate points: all same coordinates
            long long x = rnd(0, 10);
            long long y = rnd(0, 10);
            long long w = rnd(0, 10);
            for (int i = 0; i < N; ++i) {
                printf("%lld %lld %lld\n", x, y, w);
            }
        } else {
            for (int i = 0; i < N; ++i) {
                long long x = rnd(0, 10);
                long long y = rnd(0, 10);
                long long w = rnd(0, 10);
                printf("%lld %lld %lld\n", x, y, w);
            }
        }
        // queries
        if (tc == 2) {
            // full-range query covering all points (0..10)
            printf("0 0 11 11\n");
        } else {
            for (int i = 0; i < Q; ++i) {
                long long l = rnd(0, 10);
                long long d = rnd(0, 10);
                long long r = rnd(l + 1, 11);
                long long u = rnd(d + 1, 11);
                printf("%lld %lld %lld %lld\n", l, d, r, u);
            }
        }
    }
    return 0;
}
