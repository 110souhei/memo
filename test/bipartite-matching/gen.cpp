// 使い方: gen <seed>
// 出力: T / 各ケース「n m E / 辺 (l r) E 行 / N M2 / 辺 (u v) M2 行」
// 前半は左右の頂点で与える二部グラフ、後半は一般のグラフ (Graph<T> 版用。二部グラフでないこともある)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8, E = rng() % (n * m + 1);
        printf("%d %d %d\n", n, m, E);
        for (int i = 0; i < E; i++) printf("%d %d\n", (int)(rng() % n), (int)(rng() % m));   // 多重辺あり
        int N = 1 + rng() % 10, M2 = rng() % 15;
        vector<int> side(N);
        for (auto& s : side) s = rng() % 2;
        bool force = rng() % 4 != 0;   // 多くは二部グラフにする
        vector<pair<int, int>> es;
        for (int t = 0; t < 200 && (int)es.size() < M2; t++) {
            int u = rng() % N, v = rng() % N;
            if (u == v || (force && side[u] == side[v])) continue;
            es.emplace_back(u, v);
        }
        printf("%d %d\n", N, (int)es.size());
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
