// 使い方: gen <seed>
// 出力: T / 各ケース: n q / a b c (n 行、一次関数 a x + b と整数 c) / l r (q 行、0 <= l < r <= n)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long MOD = 998244353;
    int T = 6;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int n, kind = rng() % 6;
        if (tc == 0) n = 1;
        else if (kind == 0) n = 1 << (rng() % 9);
        else if (kind == 1) n = (1 << (rng() % 9)) + 1;
        else if (kind == 2) n = 1 + rng() % 10;
        else n = 1 + rng() % 300;
        int q = 200;
        // 値の幅: 同じ値ばかり / 小さい / 大きい
        int vk = rng() % 3;
        long long V = vk == 1 ? 5 : MOD;
        long long C = vk == 0 ? 1 : vk == 1 ? 10 : 2000000000000LL;
        long long a0 = rng() % MOD, b0 = rng() % MOD;
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) {
            long long a = vk == 0 ? a0 : rng() % V, b = vk == 0 ? b0 : rng() % V;
            long long c = (long long)(rng() % C) - C / 2;
            printf("%lld %lld %lld\n", a, b, c);
        }
        for (int i = 0; i < q; i++) {
            int l, r, t = rng() % 4;
            if (t == 0) l = rng() % n, r = l + 1;
            else if (t == 1) l = 0, r = n;
            else {
                l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                r++;
            }
            printf("%d %d\n", l, r);
        }
    }
}
