// 使い方: gen <seed>
// 出力: T / 各ケース: n q / a (n 個) / w (n 個) / l r (q 行、0 <= l <= r <= n の半開区間)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 5;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n;
        int kind = rng() % 6;
        if (kind == 0) n = rng() % 3;  // 0, 1, 2
        else if (kind == 1) n = 64 * (1 + rng() % 4) + (int)(rng() % 3) - 1;  // 64 の倍数の前後
        else if (kind == 2) n = (1 << (rng() % 9)) + (int)(rng() % 3) - 1;  // 2 冪の前後
        else n = 1 + rng() % (rng() % 2 ? 10 : 300);
        n = max(n, 0);
        int q = rng() % 300;
        // 値: 全部同じ / 全部異なる / 少ない種類 / 周期的 / 負や 10^18 程度
        int vk = rng() % 5;
        long long V = 1 + rng() % 20;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            if (vk == 0) a[i] = 7;
            else if (vk == 1) a[i] = (long long)i * 3 - 100;
            else if (vk == 2) a[i] = rng() % V;
            else if (vk == 3) a[i] = i % V;
            else a[i] = (long long)(rng() % V) * 99999999999999999LL - 1000000000000000000LL;
        }
        // 重み: 値ごとに決める / 位置ごとにばらばら (区間で最初の出現の重みを使う)
        bool per_value = rng() % 2;
        vector<long long> w(n);
        for (int i = 0; i < n; i++) {
            if (per_value) w[i] = (a[i] % 1000000007 + 1000000007) % 1000000007 * 1000 + 1;
            else w[i] = (long long)(rng() % 2000000001) - 1000000000;
        }
        printf("%d %d\n", n, q);
        for (int i = 0; i < n; i++) printf("%lld ", a[i]);
        printf("\n");
        for (int i = 0; i < n; i++) printf("%lld ", w[i]);
        printf("\n");
        for (int i = 0; i < q; i++) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            if (rng() % 8 == 0) l = 0, r = n;
            printf("%d %d\n", l, r);
        }
    }
}
