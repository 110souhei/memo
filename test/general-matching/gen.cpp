// 使い方: gen <seed>
// 出力: T / 各ケース「n m / 辺 (u v) m 行」。0 <= n <= 14。自己ループ・多重辺を含む
// 奇閉路 (花) のあるグラフを多めにし、頂点番号はシャッフルする
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](int a, int b) { return a + (int)(rng() % (b - a + 1)); };   // [a, b]
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 10, n = rnd(1, 14);
        vector<pair<int, int>> es;
        auto add_cycle = [&](const vector<int>& vs) {
            int k = vs.size();
            for (int i = 0; i < k; i++) es.emplace_back(vs[i], vs[(i + 1) % k]);
        };
        auto add_random = [&](int cnt) {
            for (int i = 0; i < cnt && n >= 2; i++) {
                int u = rng() % n, v = rng() % n;
                if (u != v) es.emplace_back(u, v);
            }
        };
        if (type == 0) {
            // 小さい・空のグラフ
            n = rnd(0, 3);
            int m = n == 0 ? 0 : rnd(0, 4);
            for (int i = 0; i < m; i++) es.emplace_back(rng() % n, rng() % n);
        } else if (type == 1) {
            // 密度ランダム
            int p = rnd(5, 70);
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if ((int)(rng() % 100) < p) es.emplace_back(u, v);
        } else if (type == 2) {
            // 奇閉路をいくつか並べ、少しの辺で繋ぐ
            int v = 0;
            while (v < n) {
                int k = min(n - v, 2 * rnd(1, 3) + 1);
                vector<int> vs(k);
                iota(vs.begin(), vs.end(), v);
                if (k >= 3) add_cycle(vs);
                else if (k == 2) es.emplace_back(v, v + 1);
                v += k;
            }
            add_random(rnd(0, n / 2));
        } else if (type == 3) {
            // 完全グラフから少し抜く
            for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (rng() % 8) es.emplace_back(u, v);
        } else if (type == 4) {
            // パス・スター・閉路
            int s = rng() % 3;
            for (int v = 1; v < n; v++) es.emplace_back(s == 1 ? 0 : v - 1, v);
            if (s == 2 && n >= 3) es.emplace_back(n - 1, 0);
        } else if (type == 5) {
            // 茎 (パス) の先に奇閉路、閉路の頂点からぶら下がる辺
            n = max(n, 4);
            int stem = rnd(1, n - 3), k = n - stem;
            if (k % 2 == 0) k--, stem++;
            for (int v = 1; v < stem; v++) es.emplace_back(v - 1, v);
            vector<int> vs(k);
            iota(vs.begin(), vs.end(), stem);
            add_cycle(vs);
            es.emplace_back(stem - 1, stem + (int)(rng() % k));
            add_random(rnd(0, 3));
        } else if (type == 6) {
            // 二部グラフ
            vector<int> side(n);
            for (auto& s : side) s = rng() % 2;
            for (int t = 0; t < 3 * n; t++) {
                int u = rng() % n, v = rng() % n;
                if (side[u] != side[v]) es.emplace_back(u, v);
            }
        } else if (type == 7) {
            // 三角形をたくさん重ねる (入れ子の花)
            n = max(n, 3);
            int k = rnd(1, n);
            for (int t = 0; t < k; t++) {
                int a = rng() % n, b = rng() % n, c = rng() % n;
                if (a == b || b == c || a == c) continue;
                add_cycle({a, b, c});
            }
        } else if (type == 8) {
            // 疎なランダムグラフ
            add_random(rnd(n / 2, n + 2));
        } else {
            // ランダムな木に、深さの偶奇が同じ頂点どうしの辺 (奇閉路を作る) を足す
            vector<int> dep(n, 0);
            for (int v = 1; v < n; v++) {
                int p = rng() % v;
                dep[v] = dep[p] + 1;
                es.emplace_back(p, v);
            }
            int k = rnd(1, 4);
            for (int t = 0; t < 50 && k > 0; t++) {
                int u = rng() % n, v = rng() % n;
                if (u != v && dep[u] % 2 == dep[v] % 2) es.emplace_back(u, v), k--;
            }
        }
        if (n >= 1 && rng() % 3 == 0) {
            // 自己ループ
            int k = rnd(1, 3);
            for (int i = 0; i < k; i++) {
                int v = rng() % n;
                es.emplace_back(v, v);
            }
        }
        if (!es.empty() && rng() % 3 == 0) {
            // 多重辺
            int k = rnd(1, 4);
            for (int i = 0; i < k; i++) es.push_back(es[rng() % es.size()]);
        }
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) {
            if (rng() % 2) swap(u, v);
            printf("%d %d\n", perm[u], perm[v]);
        }
    }
}
