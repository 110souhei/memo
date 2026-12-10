// 使い方: gen <seed>
// 出力: T / 各ケース「n root / 辺 (u v w) n-1 行 / q / クエリ q 行 (k v_1 ... v_k)」。木はランダム・パス・スター
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 15;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 25, type = rng() % 3;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        printf("%d %d\n", n, (int)(rng() % n));
        for (int i = 1; i < n; i++) {
            int p = type == 0 ? rng() % i : type == 1 ? i - 1 : 0;
            printf("%d %d %d\n", perm[p], perm[i], (int)(rng() % 10));
        }
        int q = 8;
        printf("%d\n", q);
        for (int i = 0; i < q; i++) {
            int k = 1 + rng() % min(n + 2, 8);
            printf("%d", k);
            for (int j = 0; j < k; j++) printf(" %d", (int)(rng() % n));   // 重複あり
            printf("\n");
        }
    }
}
