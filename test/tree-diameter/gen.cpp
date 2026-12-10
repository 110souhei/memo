// 使い方: gen <seed>
// 出力: T / 各ケース「n root / u v w (n-1 行、0-indexed)」。コストは 0 以上
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 4 ? 12 : 200);
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        bool big = rng() % 4 == 0, zero = rng() % 4 == 0;
        printf("%d %d\n", n, (int)(rng() % n));
        for (int i = 1; i < n; i++) {
            int p = rng() % 3 ? rng() % i : i - 1;  // ときどき長いパスにする
            long long w = big ? rng() % 1000000000000LL : rng() % (zero ? 2 : 10);
            printf("%d %d %lld\n", perm[i], perm[p], w);
        }
    }
}
