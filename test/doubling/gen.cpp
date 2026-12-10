// 使い方: gen <seed>
// 出力: T / 各ケース「n max_k mono / nxt (n 個) / w (n 個) / q / クエリ q 行」
// mono = 1 なら nxt[v] >= v。クエリ「j v k」は jump と jump_sum、「m v x」は max_step (ok(u) = u <= x、mono のときだけ)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 12, mono = rng() % 2;
        long long max_k = rng() % 3 == 0 ? (long long)(rng() % 40) : (long long)(rng() >> (rng() % 63 + 1));
        printf("%d %lld %d\n", n, max_k, mono);
        for (int v = 0; v < n; v++) printf("%d ", mono ? v + (int)(rng() % (n - v)) : (int)(rng() % n));
        printf("\n");
        int wmax = max_k > (long long)1e15 ? 1 : 1000;   // 和が long long に収まるように
        for (int v = 0; v < n; v++) printf("%d ", (int)(rng() % (2 * wmax + 1)) - wmax);
        printf("\n");
        int q = 10;
        printf("%d\n", q);
        for (int i = 0; i < q; i++) {
            int v = rng() % n;
            if (mono && rng() % 2) printf("m %d %d\n", v, v + (int)(rng() % (n - v)));
            else printf("j %d %lld\n", v, max_k == 0 ? 0 : (long long)(rng() % (max_k + 1)));
        }
    }
}
