// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v (m 行、有向辺 u → v)」
// 半分くらいは DAG (隠れた順序に沿う辺だけ)、残りは閉路があり得る
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 7, m = rng() % 10;
        bool dag = rng() % 2;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; i++) {
            int a = rng() % n, b = rng() % n;
            if (dag) {
                if (a == b) b = (a + 1) % n;
                if (a > b) swap(a, b);
                if (a == b) { printf("%d %d\n", perm[0], perm[0]); continue; }  // n = 1 のときだけ自己ループ
                printf("%d %d\n", perm[a], perm[b]);
            } else {
                printf("%d %d\n", a, b);
            }
        }
    }
}
