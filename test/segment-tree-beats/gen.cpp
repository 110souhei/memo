// 使い方: gen <seed>
// 出力: T / 各ケース: n q / a (n 個) / クエリ (q 行)
//   「0 l r x」chmin、「1 l r x」chmax、「2 l r x」加算、「3 l r」和、「4 l r」最大、「5 l r」最小、「6 k」a[k]
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int T = 6;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n;
        int kind = rng() % 8;
        if (kind == 0) n = 0;
        else if (kind == 1) n = 1;
        else if (kind <= 4) n = rnd(2, 9);
        else n = rnd(10, 200);
        int q = n == 0 ? rnd(1, 10) : rnd(1, 400);
        // 値の幅: 0 なら全部 0 (同じ値ばかり)、小さい幅だと同じ値が多くなる
        long long V;
        int vk = rng() % 4;
        if (vk == 0) V = 0;
        else if (vk == 1) V = 3;
        else if (vk == 2) V = 100;
        else V = 1000000000000LL;
        long long D = vk == 0 ? 3 : V;
        // 操作の偏り: 加算を減らして chmin / chmax を多くするケースも混ぜる
        int addw = rng() % 2 ? 1 : 3;
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) printf("%lld ", rnd(-V, V));
        printf("\n");
        for (int i = 0; i < q; i++) {
            int l, r;
            if (n == 0) {
                l = r = 0;
            } else if (rng() % 4 == 0) {
                l = 0, r = n;
            } else {
                l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) swap(l, r);
            }
            int ty;
            if (rng() % 2) {
                int w = rng() % (2 + addw);
                ty = w < 2 ? w : 2;
            } else {
                ty = 3 + rng() % 4;
                if (ty == 6 && n == 0) ty = 3;
            }
            if (ty <= 1) printf("%d %d %d %lld\n", ty, l, r, rnd(-D, D));
            else if (ty == 2) printf("%d %d %d %lld\n", ty, l, r, rnd(-D, D) / (rng() % 2 ? 1 : 10));
            else if (ty <= 5) printf("%d %d %d\n", ty, l, r);
            else printf("6 %d\n", (int)(rng() % n));
        }
    }
}
