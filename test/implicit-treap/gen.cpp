// 使い方: gen <seed>
// 出力: T / 各ケース「n q / 初期値 n 個 / 操作 q 行」(値は 0 から 9)
// 操作: "i p x" 位置 p に挿入 / "e p" 削除 / "r l r" 反転 / "a l r b c" 各値を b x + c に / "s l r" 集約 / "t p x" 値を x に / "v" 列全体
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 15;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 10, q = 1 + rng() % 40;
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % 10));
        printf("\n");
        for (int i = 0; i < q; i++) {
            int t = rng() % 7;
            auto lr = [&]() { int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r); return make_pair(l, r); };
            if (t == 0 || n == 0) {
                printf("i %d %d\n", (int)(rng() % (n + 1)), (int)(rng() % 10));
                n++;
            } else if (t == 1) {
                printf("e %d\n", (int)(rng() % n));
                n--;
            } else if (t == 2) {
                auto [l, r] = lr();
                printf("r %d %d\n", l, r);
            } else if (t == 3) {
                auto [l, r] = lr();
                printf("a %d %d %d %d\n", l, r, (int)(rng() % 10), (int)(rng() % 10));
            } else if (t == 4) {
                auto [l, r] = lr();
                printf("s %d %d\n", l, r);
            } else if (t == 5) {
                printf("t %d %d\n", (int)(rng() % n), (int)(rng() % 10));
            } else {
                printf("v\n");
            }
        }
    }
}
