// 使い方: gen <seed> [big]
// 出力: <the input this program prints, line by line, with the meaning of every value>
// 答え: <exactly what sol.cpp and naive.cpp must print for each case or query, line by line>
//

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        // One large test case (512 × 512, 1 000 000 queries)
        int T = 1;
        printf("%d\n", T);
        printf("\n");                     // empty line before the only case
        int H = 512, W = 512, Q = 1000000;
        printf("%d %d %d\n", H, W, Q);

        // Generate the grid
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < W; ++j) {
                unsigned long long val = rng() % 10000000000ULL; // 0 .. 1e10
                printf("%llu ", val);
            }
            printf("\n");
        }

        // Generate the queries
        for (int k = 0; k < Q; ++k) {
            int r1 = rng() % H;
            int r2 = rng() % H;
            if (r1 == r2) r2 = H;
            if (r1 > r2) swap(r1, r2);

            int c1 = rng() % W;
            int c2 = rng() % W;
            if (c1 == c2) c2 = W;
            if (c1 > c2) swap(c1, c2);

            printf("%d %d %d %d\n", r1, c1, r2, c2);
        }
        return 0;
    }

    // Small random test cases
    int T = 20 + rng() % 31; // 20 … 50
    printf("%d\n", T);

    for (int tc = 0; tc < T; ++tc) {
        printf("\n");                     // empty line before each case
        int H = 1 + rng() % 8;            // 1 … 8
        int W = 1 + rng() % 8;            // 1 … 8
        int Q = 1 + rng() % 20;           // 1 … 20
        printf("%d %d %d\n", H, W, Q);

        // Generate the grid (values –10 … 10)
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < W; ++j) {
                int val = int(rng() % 21) - 10;
                printf("%d ", val);
            }
            printf("\n");
        }

        // Generate the queries
        for (int q = 0; q < Q; ++q) {
            int r1 = rng() % H;
            int r2 = rng() % H;
            if (r1 == r2) r2 = H;
            if (r1 > r2) swap(r1, r2);

            int c1 = rng() % W;
            int c2 = rng() % W;
            if (c1 == c2) c2 = W;
            if (c1 > c2) swap(c1, c2);

            printf("%d %d %d %d\n", r1, c1, r2, c2);
        }
    }
    return 0;
}
