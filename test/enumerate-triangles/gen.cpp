#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng;
int rnd(int l, int r) { return l + rng() % (r - l + 1); }

// 各ケース: N M / 辺 M 本 (0-indexed)。多重辺と自己ループを含むことがある
int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);
    int T = 40;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int type = t < 10 ? t : rnd(0, 9);
        int n = rnd(2, 9);
        vector<pair<int, int>> es;
        if (type == 0) {   // 辺なし、頂点なし
            n = rnd(0, 2);
        } else if (type == 1) {   // 1 頂点。自己ループだけ
            n = 1;
            int m = rnd(0, 3);
            for (int i = 0; i < m; i++) es.emplace_back(0, 0);
        } else if (type == 2) {   // 完全グラフ
            n = rnd(2, 8);
            for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) es.emplace_back(i, j);
        } else if (type == 3) {   // スター + 少しの辺
            for (int i = 1; i < n; i++) es.emplace_back(0, i);
            int k = rnd(0, 3);
            for (int i = 0; i < k && n > 2; i++) {
                int a = rnd(1, n - 1), b = rnd(1, n - 1);
                if (a != b && !count(es.begin(), es.end(), make_pair(min(a, b), max(a, b)))) es.emplace_back(min(a, b), max(a, b));
            }
        } else if (type == 4) {   // パス・閉路
            for (int i = 0; i + 1 < n; i++) es.emplace_back(i, i + 1);
            if (n > 2 && rnd(0, 1)) es.emplace_back(n - 1, 0);
        } else if (type == 5) {   // 完全二部グラフ
            int a = rnd(1, n - 1);
            for (int i = 0; i < a; i++) for (int j = a; j < n; j++) es.emplace_back(i, j);
        } else if (type == 6) {   // 少ない頂点に多重辺と自己ループ
            n = rnd(2, 5);
            int m = rnd(1, 14);
            for (int i = 0; i < m; i++) es.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
        } else if (type == 7) {   // ランダム (多重辺・自己ループあり)
            int m = rnd(0, 20);
            for (int i = 0; i < m; i++) es.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
        } else {   // 単純グラフ
            int p = rnd(10, 95);
            for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (rnd(1, 100) <= p) es.emplace_back(i, j);
        }
        // 頂点番号、辺の順番、向きを混ぜる
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [a, b] : es) {
            if (rnd(0, 1)) swap(a, b);
            printf("%d %d\n", p[a], p[b]);
        }
    }
}
