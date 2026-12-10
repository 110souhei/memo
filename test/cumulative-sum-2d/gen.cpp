// 使い方: gen <seed>
// 出力: H W / 盤面 / Q / 長方形 Q 個 (i1 j1 i2 j2) / K / 加算 K 個 (i1 j1 i2 j2 x)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (hi - lo + 1)); };
    int h = rnd(0, 30), w = rnd(0, 30);
    if (h == 0 || w == 0) h = w = 0;  // 空の盤面も試す
    long long lim = rng() % 2 ? 1000000000LL : 10;
    printf("%d %d\n", h, w);
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) printf("%lld ", rnd(-lim, lim));
        printf("\n");
    }
    auto rect = [&]() {
        int i1 = rnd(0, h), i2 = rnd(0, h), j1 = rnd(0, w), j2 = rnd(0, w);
        if (i1 > i2) swap(i1, i2);
        if (j1 > j2) swap(j1, j2);
        printf("%d %d %d %d", i1, j1, i2, j2);
    };
    int q = rnd(1, 50);
    printf("%d\n", q);
    for (int i = 0; i < q; i++) rect(), printf("\n");
    int k = rnd(0, 50);
    printf("%d\n", k);
    for (int i = 0; i < k; i++) rect(), printf(" %lld\n", rnd(-lim, lim));
}
