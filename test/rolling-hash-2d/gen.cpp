// FILE: test/rolling-hash-2d/gen.cpp
// 使い方: gen <seed> [big]
// 出力: 
//   T                          : test case の数
//   空行                       : 1 つ目のケースの前にも空行が入る
//   H W                        : grid の行数 H と列数 W (0 ≤ H, W ≤ 8)
//   H 行の文字列               : grid の各行 (行数 0 のときは無し)
//   h w                        : pattern の行数 h と列数 w (0 ≤ h, w ≤ 4)
//   h 行の文字列               : pattern の各行 (行数 0 のときは無し)
//   …                           : 以上を T 回繰り返す
//   空行が 1 つもケース内に入ることはない
// 
// ただし argv[2] が "big" の場合は、T = 1 だけを出力し、
//  1000 × 1000 の grid と 100 × 100 のパターンを生成する。
//  grid は全て' a '、パターンも全て' a 'で、
//  位置が多くなるようにする (grid と同じパターンを重ねる).

// 答え:
//  各テストケースごとに、まず整数 k (パターンが grid に現れる回数)
//  を出力し、続けて k 行に r と c (0 目基準) を行数増順・列数増順に
//  記述する。つまり、最も左上に現れる位置が最初に続き、
//  すべての同じ行に対して列が小さい順に列挙される。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int SMALL_T_MIN = 20, SMALL_T_MAX = 50;
    int T = SMALL_T_MIN + rng() % (SMALL_T_MAX - SMALL_T_MIN + 1);

    if (argc > 2 && string(argv[2]) == "big") {
        T = 1;
    }

    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // blank line before each case

        int H, W, h, w;
        string line;
        vector<string> grid, pat;

        if (T == 1 && argc > 2 && string(argv[2]) == "big") {
            // big case
            H = 1000;
            W = 1000;
            h = 100;
            w = 100;
            printf("%d %d\n", H, W);
            for (int i = 0; i < H; ++i) {
                string row(W, 'a');
                printf("%s\n", row.c_str());
            }
            printf("%d %d\n", h, w);
            for (int i = 0; i < h; ++i) {
                string row(w, 'a');
                printf("%s\n", row.c_str());
            }
            continue;
        }

        // small random case
        H = rng() % 9;  // 0..8
        W = H ? (int)(rng() % 9) : 0;  // if no rows, columns 0
        if (H == 0) W = 0;
        h = rng() % 5; // 0..4
        w = h ? (int)(rng() % 5) : 0;
        if (h == 0) w = 0;

        printf("%d %d\n", H, W);
        for (int i = 0; i < H; ++i) {
            string row;
            row.reserve(W);
            for (int j = 0; j < W; ++j) {
                row.push_back(char('a' + rng() % 26));
            }
            // If the row is intended to be empty (W == 0), output a placeholder
            // to keep the input usable by solutions that read with >>.
            if (W == 0) {
                printf(".\n");
            } else {
                printf("%s\n", row.c_str());
            }
        }

        printf("%d %d\n", h, w);
        for (int i = 0; i < h; ++i) {
            string row;
            row.reserve(w);
            for (int j = 0; j < w; ++j) {
                row.push_back(char('a' + rng() % 26));
            }
            // If pattern has zero width, print a placeholder '.' for each row
            if (w == 0) {
                printf(".\n");
            } else {
                printf("%s\n", row.c_str());
            }
        }
    }
    return 0;
}
