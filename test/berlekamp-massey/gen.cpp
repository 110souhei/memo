// 使い方: gen <seed>
// 出力: T / 各ケース 2 行
//   「n a_0 ... a_{n-1}」(mod 3 の数列、n <= 8。短い漸化式から作ったものを多めに)
//   「L N c_1 ... c_L a_0 ... a_{L-1}」(mod 998244353 の漸化式と初項、第 N 項を求める)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 9;
        vector<int> a(n);
        if (rng() % 2) {
            int L = rng() % 4;
            vector<int> c(L);
            for (auto& x : c) x = rng() % 3;
            for (int i = 0; i < n; i++) {
                if (i < L) a[i] = rng() % 3;
                else { a[i] = 0; for (int j = 1; j <= L; j++) a[i] = (a[i] + c[j - 1] * a[i - j]) % 3; }
            }
        } else {
            for (auto& x : a) x = rng() % 3;
        }
        printf("%d", n);
        for (int x : a) printf(" %d", x);
        printf("\n");
        int L = rng() % 6, N = rng() % 300;
        printf("%d %d", L, N);
        for (int i = 0; i < 2 * L; i++) printf(" %lld", (long long)(rng() % 998244353));
        printf("\n");
    }
}
