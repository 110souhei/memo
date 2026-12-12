// 使い方: gen <seed> [N の上限 (既定 12)]
// 出力: T / 各ケース「N M / 辺 (u v) M 行」。無向グラフ。自己ループ・多重辺を含むことがある
// 空グラフ、N = 1、辺なし、完全グラフ、閉路、完全多部グラフ、ランダムなグラフ (密度いろいろ) を混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int maxn = argc > 2 ? atoi(argv[2]) : 12;
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int type = t < 4 ? t : 4 + rng() % 6;
        int n = 1 + rng() % maxn;
        vector<pair<int, int>> es;
        if (type == 0) n = 0;
        else if (type == 1) n = 1;
        else if (type == 2) n = 1, es.emplace_back(0, 0);
        else if (type == 3) {
            // 辺なし
        } else if (type == 4) {
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) es.emplace_back(u, v);
        } else if (type == 5) {
            for (int v = 0; v < n; v++) if (n >= 2) es.emplace_back(v, (v + 1) % n);
        } else if (type == 6) {
            // 完全多部グラフ (彩色数は空でない部分の個数)
            int k = 1 + rng() % n;
            vector<int> part(n);
            for (auto& x : part) x = rng() % k;
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (part[u] != part[v]) es.emplace_back(u, v);
        } else {
            int pct = rng() % 101;
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if ((int)(rng() % 100) < pct) es.emplace_back(u, v);
        }
        // 多重辺 (向きも入れ替える) と、ときどき自己ループ
        if (!es.empty() && rng() % 3 == 0) {
            int c = rng() % 5;
            for (int i = 0; i < c; i++) {
                auto [u, v] = es[rng() % es.size()];
                es.emplace_back(v, u);
            }
        }
        if (type >= 4 && rng() % 8 == 0) {
            int v = rng() % n;
            es.emplace_back(v, v);
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
