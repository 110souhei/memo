// 使い方: gen <seed>
// 出力: n q / a (n 個) / l r (q 行、0 <= l <= r <= n の半開区間)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % (rng() % 2 ? 10 : 300), q = 1 + rng() % 300;
    int V = 1 + rng() % 20;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % V));
    printf("\n");
    for (int i = 0; i < q; i++) {
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
}
