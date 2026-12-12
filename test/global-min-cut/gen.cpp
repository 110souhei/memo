// 使い方: gen <seed>
// 出力: T / 各ケース「N M / 辺 (u v w) M 行」。w >= 0、多重辺と自己ループあり
// 形: ランダム、2 つの塊を細い辺でつなぐ、パス・閉路・スター、同じ重みの完全グラフ、非連結
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 7;
        int n = rng() % 8 == 0 ? rng() % 3 : 2 + rng() % 11;   // N = 0, 1, 2 も混ぜる
        ll W = vector<ll>{1, 3, 10, 1000000000}[rng() % 4];
        auto wt = [&]() { return (ll)(rng() % (W + 1)); };
        vector<tuple<int, int, ll>> es;
        if (n == 0) type = 0;
        if (type == 0) {   // ランダム
            int m = n == 0 ? 0 : rng() % 40;
            for (int i = 0; i < m; i++) es.emplace_back(rng() % n, rng() % n, wt());
        } else if (type == 1 || type == 6) {   // 2 つの塊 (どちらも 2 頂点以上になりやすくする)
            vector<int> side(n);
            for (int v = 0; v < n; v++) side[v] = v < 2 ? 0 : v < 4 ? 1 : rng() % 2;
            shuffle(side.begin(), side.end(), rng);
            int inner = 20 + rng() % 60, cross = 1 + rng() % 4;
            for (int i = 0; i < inner; i++) {
                int u = rng() % n, v = rng() % n;
                if (side[u] == side[v]) es.emplace_back(u, v, wt() + W);
            }
            for (int i = 0; i < cross; i++) {
                int u = rng() % n, v = rng() % n;
                if (side[u] != side[v]) es.emplace_back(u, v, wt());
            }
        } else if (type == 2) {   // パス・閉路・スター
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), rng);
            int k = rng() % 3;
            for (int i = 1; i < n; i++) es.emplace_back(k == 2 ? p[0] : p[i - 1], p[i], wt());
            if (k == 1 && n >= 2) es.emplace_back(p[n - 1], p[0], wt());
        } else if (type == 3) {   // 同じ重みの完全グラフ
            ll c = wt();
            for (int u = 0; u < n; u++)
                for (int v = u + 1; v < n; v++) es.emplace_back(u, v, c);
        } else if (type == 4) {   // 非連結
            vector<int> comp(n);
            int c = 2 + rng() % 3;
            for (auto& x : comp) x = rng() % c;
            int m = rng() % 50;
            for (int i = 0; i < m; i++) {
                int u = rng() % n, v = rng() % n;
                if (comp[u] == comp[v]) es.emplace_back(u, v, wt());
            }
        } else {   // 密なランダム + 自己ループ
            for (int u = 0; u < n; u++)
                for (int v = u + 1; v < n; v++)
                    if (rng() % 3) es.emplace_back(u, v, wt());
            for (int i = 0; i < 3; i++) es.emplace_back(rng() % n, 0, 0), es.emplace_back(0, 0, W);
        }
        if (n > 0 && rng() % 4 == 0) {   // 自己ループと多重辺を足す
            int v = rng() % n;
            es.emplace_back(v, v, wt());
            if (!es.empty()) es.push_back(es[rng() % es.size()]);
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v, w] : es) printf("%d %d %lld\n", u, v, w);
    }
}
