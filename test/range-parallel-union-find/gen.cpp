// 使い方: gen <seed>
// 出力: T / 各ケース「n q / x_0 .. x_{n-1} / k a b を q 行」 (0 <= a, b <= n - k)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int mod = 998244353;
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int size_type = rng() % 10;
        int n = size_type == 0 ? rng() % 3 : size_type < 6 ? 1 + rng() % 12 : 1 + rng() % 70;
        int q = 1 + rng() % 12;
        printf("%d %d\n", n, q);
        int val = rng() % 5;   // 0: 全部 0、1: 全部 mod-1、他: ランダム
        for (int i = 0; i < n; i++) {
            printf("%d%c", val == 0 ? 0 : val == 1 ? mod - 1 : (int)(rng() % mod), i == n - 1 ? '\n' : ' ');
        }
        // 0: 何でも、1: 短い区間だけ、2: 重なる区間 (周期)、3: 2 のべき乗とその前後の長さ
        int type = rng() % 4;
        for (int i = 0; i < q; i++) {
            int t = rng() % 12;
            int k, a, b;
            if (type == 1) k = rng() % (min(n, 4) + 1);
            else if (type == 3) k = clamp((1 << rng() % 7) + (int)(rng() % 3) - 1, 0, n);
            else k = rng() % (n + 1);
            if (t == 0) k = 0;
            if (t == 1) k = n;
            a = rng() % (n - k + 1), b = rng() % (n - k + 1);
            if (type == 2 && t > 1 && n > 0) {
                int p = 1 + rng() % min(n, 8);
                k = rng() % (n - p + 1);
                a = rng() % (n - p - k + 1), b = a + p;
                if (rng() % 2) swap(a, b);
            }
            if (t == 2) b = a;
            printf("%d %d %d\n", k, a, b);
        }
    }
}
