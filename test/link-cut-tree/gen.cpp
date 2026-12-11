// 使い方: gen <seed>
// 出力: T / 各ケース「n m q / 値 (a b) n 組 / 初めの辺 m 本 / 操作 q 行」(a, b は 0 から 9)
// 操作: "l u v" 辺を張る (別の木) / "c u v" 辺を切る / "s v a b" 値を設定 / "g v" 値 / "p u v" パスの集約 (同じ木)
//       "q u v" 連結か / "a u v r" r を根とした LCA (別の木もある) / "e v" v を根にする
#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng;
int rnd(int n) { return rng() % n; }

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 15;
    printf("%d\n", T);
    while (T--) {
        int type = rnd(7);
        int n = type == 0 ? 1 : 1 + rnd(12), q = 1 + rnd(50);
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        vector<pair<int, int>> init;
        for (int i = 1; i < n; i++) {
            if (type == 2) init.push_back({perm[i - 1], perm[i]});                // パス
            else if (type == 3) init.push_back({perm[0], perm[i]});               // スター
            else if (type >= 4 && rnd(10) < 7) init.push_back({perm[rnd(i)], perm[i]});  // ランダムな森
        }
        set<pair<int, int>> edges;
        vector<set<int>> adj(n);
        auto add = [&](int u, int v) { edges.insert(minmax(u, v)), adj[u].insert(v), adj[v].insert(u); };
        auto del = [&](int u, int v) { edges.erase(minmax(u, v)), adj[u].erase(v), adj[v].erase(u); };
        for (auto [u, v] : init) add(u, v);
        // 頂点ごとの木の番号
        auto comp = [&]() {
            vector<int> c(n, -1);
            for (int s = 0; s < n; s++) {
                if (c[s] >= 0) continue;
                vector<int> st = {s};
                c[s] = s;
                while (!st.empty()) {
                    int x = st.back();
                    st.pop_back();
                    for (int y : adj[x]) if (c[y] < 0) c[y] = s, st.push_back(y);
                }
            }
            return c;
        };
        // v と同じ木の頂点を 1 つ
        auto same = [&](const vector<int>& c, int v) {
            vector<int> cand;
            for (int i = 0; i < n; i++) if (c[i] == c[v]) cand.push_back(i);
            return cand[rnd(cand.size())];
        };

        printf("%d %d %d\n", n, (int)init.size(), q);
        int a0 = rnd(10), b0 = rnd(10);
        for (int i = 0; i < n; i++) {
            if (type == 1) printf("%d %d ", a0, b0);   // 同じ値ばかり
            else printf("%d %d ", rnd(10), rnd(10));
        }
        printf("\n");
        for (auto [u, v] : init) printf("%d %d\n", u, v);
        for (int i = 0; i < q; i++) {
            auto c = comp();
            while (true) {
                int t = rnd(100);
                if (t < 15) {
                    vector<pair<int, int>> cand;
                    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (c[u] != c[v]) cand.push_back({u, v});
                    if (cand.empty()) continue;
                    auto [u, v] = cand[rnd(cand.size())];
                    printf("l %d %d\n", u, v);
                    add(u, v);
                } else if (t < 27) {
                    if (edges.empty()) continue;
                    auto it = edges.begin();
                    advance(it, rnd(edges.size()));
                    auto [u, v] = *it;
                    if (rnd(2)) swap(u, v);
                    printf("c %d %d\n", u, v);
                    del(u, v);
                } else if (t < 37) {
                    printf("s %d %d %d\n", rnd(n), rnd(10), rnd(10));
                } else if (t < 42) {
                    printf("g %d\n", rnd(n));
                } else if (t < 67) {
                    int u = rnd(n);
                    printf("p %d %d\n", u, same(c, u));
                } else if (t < 77) {
                    int u = rnd(n), v = rnd(2) ? rnd(n) : same(c, u);
                    printf("q %d %d\n", u, v);
                } else if (t < 90) {
                    int r = rnd(n), u, v;
                    if (rnd(10) < 6) u = same(c, r), v = same(c, r);
                    else u = rnd(n), v = rnd(n);
                    printf("a %d %d %d\n", u, v, r);
                } else {
                    printf("e %d\n", rnd(n));
                }
                break;
            }
        }
    }
}
