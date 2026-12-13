// 使い方: gen <seed> [big]
// 出力:
//   T
//   (for each case)
//     <空行>
//     N                      // 1〜8 (small) もしくは 5000 (big)
//     r[0] r[1] … r[N−1]     // Toeplitz 系の第一列 (整数)
//     y[0] y[1] … y[N−1]     // 右辺ベクトル (整数)
//     p                      // p∈[1,N−1]（N>1 のときのみ）
// 答え: 各テストケースについて
//   1 行目に Toeplitz‐ソルバーの結果 x[0] … x[N−1] を 9 桁の小数でスペース区切りで出力し、
//   2 行目に N≥2 の場合は AR 系の係数 a1 … ap と誤差 err を 9 桁の小数でスペース区切りで出力する。  
//   （N＝1 のとき AR 係数は出力しない）
//   すべての数は固定小数点（例: 0.123456789 と出力）で、負数も同様に表す。
//   sol.cpp と naive.cpp は上記フォーマットで結果を同じ順序・精度で出力すること。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool bigMode = (argc > 2 && string(argv[2]) == "big");

    int T = bigMode ? 1 : int(20 + rng() % 31); // 20〜50
    printf("%d\n", T);

    for (int caseIdx = 0; caseIdx < T; ++caseIdx) {
        printf("\n"); // 空行

        int N;
        vector<long long> r;
        vector<int> y;
        int p = -1;

        if (bigMode) {
            N = 5000;
            int seqLen = N + 5;
            vector<int> s(seqLen);
            for (int i = 0; i < seqLen; ++i) s[i] = int(rng() % 11) - 5; // [-5,5]
            r.resize(N);
            for (int k = 0; k < N; ++k) {
                long long sum = 0;
                for (int t = 0; t + k < seqLen; ++t) {
                    sum += 1LL * s[t] * s[t + k];
                }
                r[k] = sum;
            }
            r[0] += N; // ensure r[0] > 0
            y.resize(N);
            for (int i = 0; i < N; ++i) y[i] = int(rng() % 21) - 10; // [-10,10]
            p = N - 1; // maximal AR order
        } else {
            N = int(1 + rng() % 8); // 1..8
            int seqLen = N + 5;
            vector<int> s(seqLen);
            for (int i = 0; i < seqLen; ++i) s[i] = int(rng() % 11) - 5; // [-5,5]
            r.resize(N);
            for (int k = 0; k < N; ++k) {
                long long sum = 0;
                for (int t = 0; t + k < seqLen; ++t) {
                    sum += 1LL * s[t] * s[t + k];
                }
                r[k] = sum;
            }
            r[0] += N; // ensure r[0] > 0
            y.resize(N);
            for (int i = 0; i < N; ++i) y[i] = int(rng() % 21) - 10; // [-10,10]
            if (N > 1) p = int(1 + rng() % (N - 1)); // 1..N-1
        }

        // N
        printf("%d\n", N);

        // r[0] … r[N-1]
        for (int i = 0; i < N; ++i) {
            if (i) putchar(' ');
            printf("%lld", r[i]);
        }
        putchar('\n');

        // y[0] … y[N-1]
        for (int i = 0; i < N; ++i) {
            if (i) putchar(' ');
            printf("%d", y[i]);
        }
        putchar('\n');

        // p (if N>1)
        if (N > 1) {
            printf("%d\n", p);
        }
    }

    return 0;
}
