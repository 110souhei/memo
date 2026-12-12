#include <bits/stdc++.h>
using namespace std;

// 入力: T、各ケース N M / 辺 u v w / K / ターミナル (重複あり)
int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long l, long long r) { return (long long)(rng() % (r - l + 1)) + l; };
    int T = 24;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n = rnd(1, 9), k = rnd(0, 6), type = rnd(0, 6);
        long long wmax = vector<long long>{0, 1, 3, 20, 80000000}[rnd(0, 4)], wmin = rnd(0, 1) && wmax ? 1 : 0;
        if (t == 0 && rnd(0, 3) == 0) n = 0, k = 0;
        if (t == 1) n = 1;
        vector<pair<int, int>> e;
        if (n > 0) {
            if (type == 0) {   // パス
                for (int i = 1; i < n; i++) e.emplace_back(i - 1, i);
            } else if (type == 1) {   // スター (中心はターミナルとは限らない)
                for (int i = 1; i < n; i++) e.emplace_back(0, i);
            } else if (type == 2) {   // ランダムな木 + 余分な辺
                for (int i = 1; i < n; i++) e.emplace_back(rnd(0, i - 1), i);
                int add = rnd(0, 12 - (int)e.size());
                while (add--) e.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
            } else if (type == 3) {   // 完全グラフ
                n = min(n, 5);
                for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) e.emplace_back(i, j);
            } else if (type == 4) {   // 3 x 3 の格子
                n = 9;
                for (int i = 0; i < 9; i++) {
                    if (i % 3 < 2) e.emplace_back(i, i + 1);
                    if (i < 6) e.emplace_back(i, i + 3);
                }
            } else {   // ランダム (自己ループ・多重辺・非連結あり)
                int m = rnd(0, 12);
                while (m--) e.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
            }
        }
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        shuffle(id.begin(), id.end(), rng);
        shuffle(e.begin(), e.end(), rng);
        printf("%d %d\n", n, (int)e.size());
        for (auto [u, v] : e) {
            if (rnd(0, 1)) swap(u, v);
            printf("%d %d %lld\n", id[u], id[v], rnd(wmin, wmax));
        }
        bool dup = rnd(0, 2) == 0;   // 重複を許す
        if (!dup) k = min(k, n);
        shuffle(id.begin(), id.end(), rng);
        printf("%d\n", k);
        for (int i = 0; i < k; i++) printf("%d ", dup ? (int)rnd(0, n - 1) : id[i]);
        puts("");
    }
}
