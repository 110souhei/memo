// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v (m 行、無向辺)」。非連結・多重辺・自己ループあり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 12 ? 2 + rng() % 7 : 1, type = rng() % 9;
        vector<pair<int, int>> es;
        auto rnd = [&]() { return (int)(rng() % n); };
        if (type <= 2) {
            // ランダム (自己ループ・多重辺あり)
            int m = rng() % 14;
            for (int i = 0; i < m; i++) {
                int u = rnd(), v = rng() % 6 ? rnd() : u;
                es.emplace_back(u, v);
            }
        } else if (type == 3) {
            // 森 + 少しの辺 (橋と関節点が多い)
            for (int v = 1; v < n; v++) if (rng() % 5) es.emplace_back(rng() % v, v);
            int extra = rng() % 3;
            for (int i = 0; i < extra; i++) es.emplace_back(rnd(), rnd());
        } else if (type <= 5) {
            // 閉路をいくつか頂点でつなげたもの
            int cnt = 1 + rng() % 3;
            for (int c = 0; c < cnt; c++) {
                int len = 1 + rng() % 4;
                vector<int> cyc(len);
                for (auto& x : cyc) x = rnd();
                for (int i = 0; i < len; i++) es.emplace_back(cyc[i], cyc[(i + 1) % len]);
            }
        } else if (type == 6) {
            // スター (辺が重なることもある)
            int c = rnd(), m = rng() % 10;
            for (int i = 0; i < m; i++) es.emplace_back(c, rnd());
        } else if (type == 7) {
            // 辺なし、または自己ループだけ
            int m = rng() % 3;
            for (int i = 0; i < m; i++) {
                int u = rnd();
                es.emplace_back(u, u);
            }
        } else {
            // 密なグラフ
            for (int u = 0; u < n; u++) {
                for (int v = u + 1; v < n; v++) if (rng() % 3 == 0) es.emplace_back(u, v);
            }
        }
        if (es.size() > 16) es.resize(16);
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) {
            if (rng() % 2) swap(u, v);
            printf("%d %d\n", u, v);
        }
    }
}
