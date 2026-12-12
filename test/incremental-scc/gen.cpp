// 使い方: gen <seed>
// 出力: T / 各ケース「N M / x_0 ... x_{N-1} / 辺 (a b) M 行」(Library Checker の incremental_scc と同じ形式)
// 自己ループ・多重辺あり。閉路・パス・スター・N = 1・M = 0 を混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int MOD = 998244353;
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 8;
        int n = type == 7 ? 20 + rng() % 41 : 1 + rng() % 8;
        if (type == 0) n = 1;
        vector<pair<int, int>> es;
        auto rnd = [&]() { return (int)(rng() % n); };
        if (type <= 1) {
            // 一様ランダム (N = 1 なら自己ループだけ)
            int m = rng() % 20;
            for (int i = 0; i < m; i++) es.emplace_back(rnd(), rnd());
        } else if (type == 2) {
            // 大きな閉路の辺をばらばらの順に足す + 少しの余分な辺
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), rng);
            for (int i = 0; i < n; i++) es.emplace_back(p[i], p[(i + 1) % n]);
            for (int i = rng() % 4; i > 0; i--) es.emplace_back(rnd(), rnd());
            shuffle(es.begin(), es.end(), rng);
        } else if (type == 3) {
            // パスを先に、逆向きの辺を後に (多重辺も)
            for (int i = 0; i + 1 < n; i++) es.emplace_back(i, i + 1);
            for (int i = rng() % (2 * n); i > 0; i--) {
                int a = rnd(), b = rnd();
                if (a < b) swap(a, b);
                es.emplace_back(a, b);
            }
        } else if (type == 4) {
            // スター: 中心との間を両向きに行き来する辺
            int c = rnd(), m = rng() % 16;
            for (int i = 0; i < m; i++) {
                int v = rnd();
                if (rng() % 2) es.emplace_back(c, v);
                else es.emplace_back(v, c);
            }
        } else if (type == 5) {
            // 少ない種類の辺を何度も足す (多重辺ばかり)
            int k = 1 + rng() % 3, m = rng() % 15;
            vector<pair<int, int>> base;
            for (int i = 0; i < k; i++) base.emplace_back(rnd(), rnd());
            for (int i = 0; i < m; i++) es.push_back(base[rng() % k]);
        } else if (type == 6) {
            // 密なグラフ
            int m = rng() % 40;
            for (int i = 0; i < m; i++) es.emplace_back(rnd(), rnd());
        } else {
            // 中くらい: 辺が多めのランダム、たまに DAG っぽく (小さい番号から大きい番号へ) 偏らせる
            int m = rng() % 150;
            bool dag = rng() % 2;
            for (int i = 0; i < m; i++) {
                int a = rnd(), b = rnd();
                if (dag && a > b && rng() % 8) swap(a, b);
                es.emplace_back(a, b);
            }
        }
        printf("%d %d\n", n, (int)es.size());
        int xt = rng() % 3;
        for (int i = 0; i < n; i++) {
            long long x = xt == 0 ? (long long)(rng() % MOD) : xt == 1 ? (long long)(rng() % 4) : MOD - 1;
            printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
        }
        for (auto [a, b] : es) printf("%d %d\n", a, b);
    }
}
