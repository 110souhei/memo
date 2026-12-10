// 使い方: gen <seed>
// 出力: N / A / Q / クエリ
//   1 l r x : x 未満の個数    2 l r x : x 以下の個数    3 l r lo hi : lo 以上 hi 未満の個数
//   4 l r x : x 未満の値の和  5 l r k : k 番目 (0-indexed) の値 (l < r のときだけ)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (hi - lo + 1)); };
    int n = rnd(0, 60);
    long long v = rng() % 2 ? 5 : 1000000000;  // 同じ値が多いケースと大きい値のケース
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%lld ", rnd(-v, v));
    printf("\n");
    int q = 100;
    printf("%d\n", q);
    while (q--) {
        int l = rnd(0, n), r = rnd(0, n);
        if (l > r) swap(l, r);
        int t = rnd(1, 5);
        if (t == 5 && l == r) t = 1;
        if (t == 3) printf("3 %d %d %lld %lld\n", l, r, rnd(-v - 1, v + 1), rnd(-v - 1, v + 1));
        else if (t == 5) printf("5 %d %d %lld\n", l, r, rnd(0, r - l - 1));
        else printf("%d %d %d %lld\n", t, l, r, rnd(-v - 1, v + 1));
    }
}
