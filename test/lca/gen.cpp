// 使い方: gen <seed>
// 出力: T / 各ケース「n root q / u v w (n-1 行) / u v k (q 行)」 (0-indexed)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 10;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 3 ? 20 : 3000), q = 100;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        int mode = rng() % 3;  // 0: ランダム, 1: パスに近い, 2: スター
        printf("%d %d %d\n", n, (int)(rng() % n), q);
        for (int i = 1; i < n; i++) {
            int p = mode == 0 ? rng() % i : mode == 1 ? max(0, i - 1 - (int)(rng() % 2)) : 0;
            printf("%d %d %lld\n", perm[i], perm[p], (long long)(rng() % 1000000000));
        }
        for (int i = 0; i < q; i++) printf("%d %d %d\n", (int)(rng() % n), (int)(rng() % n), (int)(rng() % (n + 2)) - 1);
    }
}
