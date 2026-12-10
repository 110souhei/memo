// 使い方: gen <seed>
// 出力: T / 各ケース「n / u v w (n-1 行)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 10;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % (rng() % 3 ? 12 : 1500);
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        printf("%d\n", n);
        for (int i = 1; i < n; i++) {
            int p = rng() % 2 ? rng() % i : i - 1;
            printf("%d %d %d\n", perm[i], perm[p], (int)(rng() % 1000));
        }
    }
}
