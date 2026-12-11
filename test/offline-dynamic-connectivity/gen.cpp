// 使い方: gen <seed>
// 出力: T / 各ケース「N Q / a_0 ... a_{N-1} / クエリ Q 行」
// クエリ: 0 u v 辺を足す / 1 u v 辺を 1 本消す (今ある辺) / 2 v x 値を足す / 3 v 成分の和 / 4 u v 連結か / 5 成分の数 / 6 v 成分の大きさ
// 多重辺・自己ループあり。ケースの種類: ランダム、頂点が少なく多重辺だらけ、パス、スター、
// 同じ辺の追加・削除をクエリを挟まずに続ける、頂点が多く疎、辺の操作だけ、クエリだけ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](int n) { return (int)(rng() % n); };
    int T = 30;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int kind = rnd(8);
        int N = 1 + rnd(8), Q = rnd(60);
        if (kind == 1) N = 1 + rnd(3);
        if (kind == 5) N = 10 + rnd(15);
        if (tc == 0) Q = 0;
        if (tc == 1) N = 1;
        printf("%d %d\n", N, Q);
        for (int i = 0; i < N; i++) printf("%d%c", rnd(11) - 5, i + 1 == N ? '\n' : ' ');
        vector<pair<int, int>> cur;
        auto new_edge = [&]() -> pair<int, int> {
            if (kind == 2 && N >= 2) {
                int u = rnd(N - 1);
                return {u, u + 1};
            }
            if (kind == 3) return {0, rnd(N)};
            return {rnd(N), rnd(N)};
        };
        int pa = 40, pe = 20;   // 辺の追加・削除の割合 (%)
        if (kind == 6) pa = 55, pe = 45;
        if (kind == 7) pa = 5, pe = 0;
        vector<string> out;
        while ((int)out.size() < Q) {
            int r = rnd(100);
            char buf[64];
            if (kind == 4 && rnd(3) == 0) {
                // 同じ辺の追加・削除をまとめて出す (空の区間、消してすぐ足す)
                auto [u, v] = new_edge();
                int len = 1 + rnd(4);
                for (int i = 0; i < len && (int)out.size() < Q; i++) {
                    bool has = false;
                    for (size_t j = 0; j < cur.size(); j++) {
                        if (cur[j] == make_pair(u, v) || cur[j] == make_pair(v, u)) {
                            if (rnd(2)) {
                                cur.erase(cur.begin() + j);
                                snprintf(buf, sizeof(buf), "1 %d %d", v, u);
                                has = true;
                            }
                            break;
                        }
                    }
                    if (!has) {
                        cur.emplace_back(u, v);
                        snprintf(buf, sizeof(buf), "0 %d %d", u, v);
                    }
                    out.push_back(buf);
                }
                continue;
            }
            if (r < pa) {
                auto [u, v] = new_edge();
                cur.emplace_back(u, v);
                snprintf(buf, sizeof(buf), "0 %d %d", u, v);
            } else if (r < pa + pe && !cur.empty()) {
                int j = rnd(cur.size());
                auto [u, v] = cur[j];
                cur.erase(cur.begin() + j);
                if (rnd(2)) swap(u, v);
                snprintf(buf, sizeof(buf), "1 %d %d", u, v);
            } else {
                int t = 2 + rnd(5);
                if (t == 2) snprintf(buf, sizeof(buf), "2 %d %d", rnd(N), rnd(11) - 5);
                else if (t == 3) snprintf(buf, sizeof(buf), "3 %d", rnd(N));
                else if (t == 4) snprintf(buf, sizeof(buf), "4 %d %d", rnd(N), rnd(N));
                else if (t == 5) snprintf(buf, sizeof(buf), "5");
                else snprintf(buf, sizeof(buf), "6 %d", rnd(N));
            }
            out.push_back(buf);
        }
        for (auto& s : out) puts(s.c_str());
    }
}
