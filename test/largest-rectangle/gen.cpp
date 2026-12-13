// 使い方: gen <seed> [big]
// 出力:
//   T                                 (number of test cases, 20 ≤ T ≤ 50, or 1 for big mode)
//   [空行]
//   type                               (1: histogram, 2: grid)
//   if type == 1:
//       n                               (size of the histogram, 0 ≤ n ≤ 8, or 1,000,000 for big)
//       h_0 h_1 … h_{n-1}               (n integers, space‑separated; no line for n = 0)
//   if type == 2:
//       H W                             (grid dimensions, 0 ≤ H,W ≤ 8, or 2000 2000 for big)
//       H lines, each consisting of W characters '.' or '#', no spaces between characters
// 答え:
//   各テストケースについて、1 行で大きさ（long long）が正しい「最適化された長方形の面積」を出力する。
//   - type = 1 ならヒストグラム h で得られる最大面積
//   - type = 2 なら '.' だけで構成された最大の axis‑parallel 長方形
//   いずれの場合も答えは一意である。 (重複行列に対しては大きさを報告し、位置は報告しない)

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) {
        return lo + (long long)(rng() % (hi - lo + 1));
    };
    bool big = (argc >= 3 && string(argv[2]) == "big");

    if (big) {
        // One huge grid test
        printf("1\n\n");
        // type = 2 (grid)
        printf("2\n");
        int H = 2000, W = 2000;
        printf("%d %d\n", H, W);
        string row(W, '.');
        for (int i = 0; i < H; ++i) printf("%s\n", row.c_str());
        return 0;
    }

    int T = rnd(20, 50);
    printf("%d\n", T);

    for (int tc = 0; tc < T; ++tc) {
        printf("\n");                 // empty line before each case

        int type = rng() % 2;         // 0 -> histogram (type 1), 1 -> grid (type 2)

        if (type == 0) {              // histogram case
            printf("1\n");
            int n = rnd(0, 8);
            printf("%d\n", n);
            if (n > 0) {
                vector<long long> h(n);
                for (long long &x : h) {
                    if (rng() % 10 == 0)            // few big values
                        x = rnd(1000000000000LL, 1000000000000000000LL);
                    else
                        x = rnd(0, 10);
                }
                for (int i = 0; i < n; ++i) {
                    if (i) printf(" ");
                    printf("%lld", h[i]);
                }
                printf("\n");
            }
        } else {                      // grid case
            printf("2\n");
            int H = rnd(0, 8);
            int W = rnd(0, 8);
            printf("%d %d\n", H, W);
            if (H > 0) {
                for (int i = 0; i < H; ++i) {
                    string row;
                    if (W == 0) {
                        row = "";
                    } else {
                        int pat = rng() % 4;   // 0: random, 1: all '.', 2: all '#', 3: checkerboard
                        row.resize(W);
                        if (pat == 0) {
                            for (int j = 0; j < W; ++j)
                                row[j] = rng() % 2 ? '.' : '#';
                        } else if (pat == 1) {
                            row.assign(W, '.');
                        } else if (pat == 2) {
                            row.assign(W, '#');
                        } else { // checkerboard
                            for (int j = 0; j < W; ++j)
                                row[j] = ((i + j) % 2 == 0) ? '.' : '#';
                        }
                    }
                    printf("%s\n", row.c_str());
                }
            }
        }
    }
    return 0;
}
