// 使い方: gen <seed>
// 出力: T / 各ケース「n q / 初期値 n 個 / クエリ q 行」
// クエリ: "a l r x" [l, r) に x を足す / "p i x" i に x を足す / "s l r" [l, r) の和 / "g i" i の値
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 15, q = 1 + rng() % 30;
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % 2000001) - 1000000);
        printf("\n");
        for (int i = 0; i < q; i++) {
            int t = rng() % 4, l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            long long x = (long long)(rng() % 2000001) - 1000000;
            if (t == 0) printf("a %d %d %lld\n", l, r, x);
            else if (t == 1) printf("p %d %lld\n", (int)(rng() % n), x);
            else if (t == 2) printf("s %d %d\n", l, r);
            else printf("g %d\n", (int)(rng() % n));
        }
    }
}
