// 使い方: gen <seed>
// 出力: T
// それぞれのケースは空白行で区切られる。
// 空白行の直後に1行を出力し、次の形式になる:
//   type a b c d e lo hi
// type : 1 -> 整数領域で convex_argmin を呼び出す
//        2 -> 実数領域で golden_section_min を呼び出す
// a, b, c, d, e : それぞれ整数。a,b >= 0。f(x) = a*(x-c)^2 + b*|x-d| + e
// lo, hi        : それぞれ整数 (type==1) か実数 (type==2)。整数範囲 [lo,hi] で探索する。
//                 lo <= hi である。type==2 の場合、小数点付きの数値を出力する。精度は
//                 任意だが、sol.cpp と naive.cpp は 15桁の小数で計算する想定.
//
// 答え: sol.cpp と naive.cpp はそれぞれ次のを出力すべき。
// integer (type==1) : 最小となる最小の整数 x を 1 行で出力。
// real   (type==2) : golden_section_min の argmin で得られた f(x) を 1 行で出力し、
//                    結果は 15 桁の小数で出力する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (hi - lo + 1)); };

    int T = rnd(20, 50);
    printf("%d\n", T);

    for (int t = 0; t < T; ++t) {
        printf("\n");  // 空白行

        int type = rnd(1, 2);                 // 1: integer convex, 2: real golden
        long long a = rnd(0, 2);              // a ≥ 0
        long long b = rnd(0, 2);              // b ≥ 0
        long long c = rnd(-5, 5);
        long long d = rnd(-5, 5);
        long long e = rnd(-10, 10);

        if (type == 1) {
            long long lo = rnd(0, 10);
            long long hi = lo + rnd(0, 10);
            printf("%d %lld %lld %lld %lld %lld %lld %lld\n",
                   type, a, b, c, d, e, lo, hi);
        } else {
            long long lo_int = rnd(-5, 5);
            long long hi_int = lo_int + rnd(0, 10);
            double offset_lo = (rng() % 20) / 20.0;  // 0.0 ~ 0.95
            double offset_hi = (rng() % 20) / 20.0;
            double lo = lo_int + offset_lo;
            double hi = hi_int + offset_hi;
            if (hi < lo) swap(lo, hi);
            printf("%d %lld %lld %lld %lld %lld %.15f %.15f\n",
                   type, a, b, c, d, e, lo, hi);
        }
    }
    return 0;
}
