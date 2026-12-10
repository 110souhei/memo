// 使い方: gen <seed>
// 出力: q / 「t a b」(q 行)。0: [a, b) を足す, 1: [a, b) を消す, 2: a を含む区間, 3: mex(a)
// 値は -5 から 40
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int q = 200;
    printf("%d\n", q);
    for (int i = 0; i < q; i++) {
        int t = rng() % 4, a = (int)(rng() % 46) - 5, b = (int)(rng() % 46) - 5;
        if (t <= 1 && a > b) swap(a, b);
        printf("%d %d %d\n", t, a, b);
    }
}
