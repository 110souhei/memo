// 使い方: gen <seed>
// 出力: T / 各ケース「n m / u v (m 行、無向辺)」。非連結・多重辺・自己ループあり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 12 ? 2 + rng() % 8 : 1, type = rng() % 10;
        vector<pair<int, int>> es;
        auto rnd = [&]() { return (int)(rng() % n); };
        if (type <= 1) {
            // ランダム (自己ループ・多重辺あり)
            int m = rng() % (2 * n + 4);
            for (int i = 0; i < m; i++) es.emplace_back(rnd(), rnd());
        } else if (type == 2) {
            // 大きめの疎なグラフ (次数 3 前後)
            n = 8 + rng() % 13;
            int m = n + rng() % n;
            for (int i = 0; i < m; i++) es.emplace_back(rnd(), rnd());
        } else if (type == 3) {
            // 森 + 少しの辺
            for (int v = 1; v < n; v++) if (rng() % 5) es.emplace_back(rng() % v, v);
            int extra = rng() % 5;
            for (int i = 0; i < extra; i++) es.emplace_back(rnd(), rnd());
        } else if (type == 4) {
            // パスまたは閉路で、隣どうしを 1〜3 本の辺で結ぶ
            bool cyc = rng() % 2;
            for (int v = 0; v + !cyc < n; v++) {
                int k = 1 + rng() % 3;
                for (int i = 0; i < k; i++) es.emplace_back(v, (v + 1) % n);
            }
        } else if (type == 5) {
            // 1 つの閉路 + 弦
            n = 3 + rng() % 12;
            for (int v = 0; v < n; v++) es.emplace_back(v, (v + 1) % n);
            int extra = rng() % 8;
            for (int i = 0; i < extra; i++) es.emplace_back(rnd(), rnd());
        } else if (type == 6) {
            // 閉路をいくつか頂点でつなげたもの
            int cnt = 1 + rng() % 4;
            for (int c = 0; c < cnt; c++) {
                int len = 1 + rng() % 5;
                vector<int> cyc(len);
                for (auto& x : cyc) x = rnd();
                for (int i = 0; i < len; i++) es.emplace_back(cyc[i], cyc[(i + 1) % len]);
            }
        } else if (type == 7) {
            // 小さい多重グラフの辺を細分する (成分の頂点どうしが、成分の外の頂点を通ってつながる)
            int k = 1 + rng() % 4, m = rng() % 10;
            n = k;
            for (int i = 0; i < m; i++) {
                int u = rng() % k, v = rng() % k, len = rng() % 3;
                for (int j = 0; j < len; j++) es.emplace_back(u, n), u = n++;
                es.emplace_back(u, v);
            }
        } else if (type == 8) {
            // スター (辺が重なることもある)、または辺なし・自己ループだけ
            int m = rng() % 12, c = rnd();
            bool loop = rng() % 3 == 0;
            if (loop) m /= 3;
            for (int i = 0; i < m; i++) {
                if (loop) c = rnd();
                es.emplace_back(c, loop ? c : rnd());
            }
        } else {
            // 密なグラフ
            for (int u = 0; u < n; u++) {
                for (int v = u + 1; v < n; v++) if (rng() % 2) es.emplace_back(u, v);
            }
        }
        // 頂点番号と辺の順番を混ぜる
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        if (rng() % 2) shuffle(id.begin(), id.end(), rng);
        if (rng() % 4) shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) {
            if (rng() % 2) swap(u, v);
            printf("%d %d\n", id[u], id[v]);
        }
    }
}
