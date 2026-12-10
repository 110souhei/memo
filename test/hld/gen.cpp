// 使い方: gen <seed>
// 出力: T / 各ケース「n root q / u v (n-1 行) / val (n 個) / u v k (q 行)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 10;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 3 ? 15 : 2000), q = 100, mode = rng() % 3;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        printf("%d %d %d\n", n, (int)(rng() % n), q);
        for (int i = 1; i < n; i++) {
            int p = mode == 0 ? rng() % i : mode == 1 ? max(0, i - 1 - (int)(rng() % 2)) : (int)(rng() % min(i, 3));
            printf("%d %d\n", perm[i], perm[p]);
        }
        for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % 1000000000));
        printf("\n");
        for (int i = 0; i < q; i++) printf("%d %d %d\n", (int)(rng() % n), (int)(rng() % n), (int)(rng() % (n + 2)) - 1);
    }
}
