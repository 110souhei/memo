// 使い方: gen <seed> [big]
// 出力: 
//   第1行: T
//   それぞれのテストケースは、先頭に空行を1行入れ、次のフォーマットで続く
//     n m k cutoff      (1 ≤ n,m,k ≤ 8, 1 ≤ cutoff ≤ 4 ただし big のときは 64)
//     n 行: m 個の整数 (0 ≤ val < 998244353)。行は空白区切り
//     m 行: k 個の整数 (0 ≤ val < 998244353)。行は空白区切り
//   big オプションが指定されると T = 1 で、n = m = k = 1024、cutoff = 64、全要素をランダムに生成する
// 答え: 
//   それぞれのケースについて、出力は n 行で k 個ずつ数値を空白区切りにして並べる。
//   行の末尾に改行、ケース間に空行を入れる（入力と同じ形式）。
//   すべての計算結果は 0 ≤ val < 998244353 とする。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long MOD = 998244353LL;
    bool big = (argc > 2 && string(argv[2]) == "big");

    int T;
    if (big) {
        T = 1;
    } else {
        T = 30 + rng() % 21; // 30..50 cases
    }
    printf("%d\n", T);

    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // blank line before case

        int n, m, k, cutoff;
        if (big) {
            n = m = k = 1024;
            cutoff = 64;
        } else {
            n = 1 + rng() % 8; // 1..8
            m = 1 + rng() % 8;
            k = 1 + rng() % 8;
            cutoff = 1 + rng() % 4; // 1..4
        }
        printf("%d %d %d %d\n", n, m, k, cutoff);

        // generate A: n x m
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                long long v;
                if (big) {
                    v = rng() % MOD;
                } else {
                    v = rng() % 11;            // 0..10
                    if (rng() % 20 == 0)       // occasional near-mod value
                        v = MOD - 1;
                }
                printf("%lld", v);
                if (j + 1 < m) putchar(' ');
            }
            putchar('\n');
        }

        // generate B: m x k
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < k; ++j) {
                long long v;
                if (big) {
                    v = rng() % MOD;
                } else {
                    v = rng() % 11;
                    if (rng() % 20 == 0)
                        v = MOD - 1;
                }
                printf("%lld", v);
                if (j + 1 < k) putchar(' ');
            }
            putchar('\n');
        }
    }
    return 0;
}
