// 使い方: gen <seed> [N の上限 (既定 20)]
// 出力: T / 各ケース「N M / 辺 (u v) M 行」。無向グラフ。自己ループ・多重辺を含むことがある
// 空グラフ、N = 1、辺なし、完全グラフ、パス、スター、閉路、ランダムなグラフ (密度いろいろ) を混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int maxn = argc > 2 ? atoi(argv[2]) : 20;
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int type = t < 4 ? t : 4 + rng() % 8;
        int lim = rng() % 4 == 0 ? maxn : min(maxn, 14);
        int n = 1 + rng() % lim;
        vector<pair<int, int>> es;
        if (type == 0) n = 0;
        else if (type == 1) n = 1;
        else if (type == 2) n = 1, es.emplace_back(0, 0);
        else if (type == 3) {
            // 辺なし
        } else if (type == 4) {
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) es.emplace_back(u, v);
        } else if (type == 5) {
            for (int v = 1; v < n; v++) es.emplace_back(v - 1, v);
        } else if (type == 6) {
            int c = rng() % n;
            for (int v = 0; v < n; v++) if (v != c) es.emplace_back(c, v);
        } else if (type == 7) {
            for (int v = 0; v < n; v++) if (n >= 2) es.emplace_back(v, (v + 1) % n);
        } else {
            // 次数 3 以上の頂点が多くなるよう、低めの密度も多めに
            int pct = rng() % 2 ? rng() % 30 : rng() % 101;
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if ((int)(rng() % 100) < pct) es.emplace_back(u, v);
        }
        // 頂点番号を混ぜる
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        for (auto& [u, v] : es) u = perm[u], v = perm[v];
        // 多重辺 (向きも入れ替える) と、ときどき自己ループ
        if (!es.empty() && rng() % 3 == 0) {
            int c = rng() % 5;
            for (int i = 0; i < c; i++) {
                auto [u, v] = es[rng() % es.size()];
                es.emplace_back(v, u);
            }
        }
        if (type >= 3 && rng() % 4 == 0) {
            int c = 1 + rng() % 3;
            for (int i = 0; i < c; i++) {
                int v = rng() % n;
                es.emplace_back(v, v);
            }
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
