// 使い方: gen <seed>
// 出力: q / 「n k」(q 行)。n, k は -2 から 300 くらい
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int q = 200, M = rng() % 2 ? 10 : 300;
    printf("%d\n", q);
    for (int i = 0; i < q; i++) printf("%d %d\n", (int)(rng() % (M + 3)) - 2, (int)(rng() % (M + 3)) - 2);
}
