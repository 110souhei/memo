// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v (m 行、無向)」。半分は二部グラフになるように作る
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 10, m = rng() % 12;
        bool bip = rng() % 2;
        vector<int> side(n);
        for (auto& s : side) s = rng() % 2;
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (bip && side[u] == side[v]) {
                int k = 0;
                while (k < 20 && side[u] == side[v]) v = rng() % n, k++;
                if (side[u] == side[v]) { printf("%d %d\n", u, u); continue; }  // 自己ループ (二部でなくなる)
            }
            printf("%d %d\n", u, v);
        }
    }
}
