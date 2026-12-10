// 使い方: gen <seed>
// 出力: T / 各ケース「n m directed / 辺 (u v) m 行」。自己ループ・多重辺あり。DAG や森になりやすいケースも混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8, m = rng() % 10, directed = rng() % 2;
        bool acyclic = rng() % 2;   // 向きを番号順に揃える (有向なら DAG)
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        if (!directed && acyclic) m = min(m, n - 1);
        vector<pair<int, int>> es;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (acyclic) {
                if (u == v) continue;
                if (u > v) swap(u, v);
                if (!directed) u = rng() % (v == 0 ? 1 : v);   // 森になりやすく
                if (u == v) continue;
            } else if (rng() % 10 == 0) {
                v = u;   // 自己ループ
            }
            es.emplace_back(perm[u], perm[v]);
        }
        printf("%d %d %d\n", n, (int)es.size(), directed);
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
