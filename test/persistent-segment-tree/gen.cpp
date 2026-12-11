// 使い方: gen <seed>
// 出力: T / 各ケース「前半 + 後半」
// 前半 (アフィン変換の合成 x -> a x + b、mod 998244353。順番が大事なモノイド)
//   n q / (a b) を n 組 / クエリ q 行。版 0 はすべて恒等写像、版 1 は与えた配列で、更新のたびに次の番号の版ができる
//   「0 v k a b」版 v の a[k] を (a, b) にする、「1 v k a b」版 v の a[k] のあとに (a, b) を合成する
//   「2 v l r」版 v の [l, r) の合成を出す、「3 v k」版 v の a[k] を出す
// 後半 (値ごとの個数の和。区間 k 番目の形)
//   n m q / A (n 個、0 以上 m 未満) / クエリ q 行。版 i は A の先頭 i 個の値ごとの個数 (長さ m)
//   「4 i lo k」版 i で [lo, r) の個数が k 以下になる最大の r、「5 l r lo k」A[l, r) で同じことをする
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long MOD = 998244353;
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        // 前半
        int n = rng() % 8 == 0 ? rng() % 2 : 1 + rng() % (rng() % 2 ? 6 : 60), q = 200;
        long long V = rng() % 3 == 0 ? 2 : MOD;   // 同じ値ばかりのケース
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) printf("%lld %lld ", (long long)(rng() % V), (long long)(rng() % V));
        printf("\n");
        int vers = 2;
        for (int i = 0; i < q; i++) {
            int t = n == 0 ? 2 : rng() % 4, v = rng() % vers;
            if (t <= 1) {
                printf("%d %d %d %lld %lld\n", t, v, (int)(rng() % n), (long long)(rng() % V), (long long)(rng() % V));
                vers++;
            } else if (t == 2) {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) swap(l, r);
                printf("2 %d %d %d\n", v, l, r);
            } else {
                printf("3 %d %d\n", v, (int)(rng() % n));
            }
        }
        // 後半
        int n2 = rng() % 8 == 0 ? rng() % 2 : 1 + rng() % (rng() % 2 ? 6 : 60);
        int m = rng() % 8 == 0 ? 1 : 1 + rng() % (rng() % 2 ? 6 : 60);
        int q2 = 200;
        int W = rng() % 4 == 0 ? min(m, 1 + (int)(rng() % 2)) : m;   // 同じ値ばかりのケース
        printf("%d %d %d\n", n2, m, q2);
        for (int i = 0; i < n2; i++) printf("%d ", (int)(rng() % W));
        printf("\n");
        for (int i = 0; i < q2; i++) {
            int lo = rng() % 2 ? 0 : rng() % (m + 1);
            if (rng() % 2) {
                int v = rng() % (n2 + 1);
                printf("4 %d %d %d\n", v, lo, (int)(rng() % (v + 1)));
            } else {
                int l = rng() % (n2 + 1), r = rng() % (n2 + 1);
                if (l > r) swap(l, r);
                printf("5 %d %d %d %d\n", l, r, lo, (int)(rng() % (r - l + 1)));
            }
        }
    }
}
