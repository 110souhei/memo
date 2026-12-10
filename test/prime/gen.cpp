// 使い方: gen <seed>
// 出力: N q / x (q 個、1 <= x <= N)
// N は篩の大きさ。各 x を篩と O(√n) の関数の両方で調べる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int N = 1 + rng() % (rng() % 2 ? 100 : 1000000), q = 30;
    printf("%d %d\n", N, q);
    for (int i = 0; i < q; i++) {
        int x = 1 + rng() % N;
        if (i < 3) x = N - i > 0 ? N - i : 1;
        printf("%d ", x);
    }
    printf("\n");
}
