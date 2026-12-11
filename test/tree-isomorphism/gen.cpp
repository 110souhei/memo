// 使い方: gen <seed>
// 出力: T / 各ケース「K / 木ごとに N r と辺 (u v) N-1 行」(K 本の木、r は根)
// 木の形はランダム・パス・スター・毛虫・二分木風。前の木の頂点番号を付け替えた写し (同型) も混ぜる
#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng;

int rnd(int n) { return rng() % n; }

vector<pair<int, int>> make_tree(int n) {
    vector<pair<int, int>> es;
    int type = rnd(5);
    for (int i = 1; i < n; i++) {
        int p;
        if (type == 0) p = rnd(i);                          // ランダム
        else if (type == 1) p = i - 1;                      // パス
        else if (type == 2) p = 0;                          // スター
        else if (type == 3) p = rnd(2) ? max(0, i - 2) : rnd(i);   // 毛虫寄り
        else p = (i - 1) / 2;                               // 二分木
        es.emplace_back(p, i);
    }
    return es;
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int K = 1 + rnd(4);
        printf("%d\n", K);
        vector<int> ns;
        vector<vector<pair<int, int>>> trees;
        vector<int> roots;
        for (int k = 0; k < K; k++) {
            int n;
            vector<pair<int, int>> es;
            int r;
            if (k > 0 && rnd(2)) {
                // 前の木の写し。根も写すことが多い
                int j = rnd(k);
                n = ns[j];
                vector<int> perm(n);
                iota(perm.begin(), perm.end(), 0);
                shuffle(perm.begin(), perm.end(), rng);
                for (auto [u, v] : trees[j]) es.emplace_back(perm[u], perm[v]);
                r = rnd(3) ? perm[roots[j]] : rnd(n);
            } else {
                n = rnd(6) ? 1 + rnd(8) : 1 + rnd(40);
                auto t = make_tree(n);
                vector<int> perm(n);
                iota(perm.begin(), perm.end(), 0);
                shuffle(perm.begin(), perm.end(), rng);
                for (auto [u, v] : t) es.emplace_back(perm[u], perm[v]);
                r = rnd(n);
            }
            shuffle(es.begin(), es.end(), rng);
            for (auto& [u, v] : es) if (rnd(2)) swap(u, v);
            ns.push_back(n), trees.push_back(es), roots.push_back(r);
            printf("%d %d\n", n, r);
            for (auto [u, v] : es) printf("%d %d\n", u, v);
        }
    }
}
