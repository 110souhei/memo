// 使い方: gen <seed>
// 出力: T / 各ケース「n m directed start / 辺 (u v) m 行」。start は -1 か頂点。自己ループ・多重辺あり
// 半分ほどはランダムな歩道から辺を作る (オイラー路を持ちやすい)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 6, m = rng() % 8, directed = rng() % 2;
        vector<pair<int, int>> es;
        if (rng() % 2) {
            int v = rng() % n;
            for (int i = 0; i < m; i++) {
                int u = rng() % 5 == 0 ? v : (int)(rng() % n);
                es.emplace_back(v, u);
                v = u;
            }
            shuffle(es.begin(), es.end(), rng);
            if (!directed) for (auto& [a, b] : es) if (rng() % 2) swap(a, b);
        } else {
            for (int i = 0; i < m; i++) es.emplace_back(rng() % n, rng() % n);
        }
        int start = rng() % 2 ? -1 : (int)(rng() % n);
        printf("%d %d %d %d\n", n, m, directed, start);
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
