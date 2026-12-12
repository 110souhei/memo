// 使い方: gen <seed>
// 出力: T / 各ケース「N M / 辺 (u v w) M 行」。N <= 10、w >= 0、多重辺と自己ループあり
// 形: ランダム、塊を細い辺でつなぐ、パス・閉路・スター、同じ重みの完全グラフ、非連結、格子
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int type = rng() % 7;
        int n = rng() % 10 == 0 ? rng() % 3 : 3 + rng() % 8;   // N = 0, 1, 2 も混ぜる
        ll W = vector<ll>{1, 3, 10, 1000000000, 1000000000000}[rng() % 5];
        auto wt = [&]() { return (ll)(rng() % (W + 1)); };
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        vector<tuple<int, int, ll>> es;
        if (n == 0) type = 0;
        if (type == 0) {   // ランダム
            int m = n == 0 ? 0 : rng() % 30;
            for (int i = 0; i < m; i++) es.emplace_back(rng() % n, rng() % n, wt());
        } else if (type == 1 || type == 4) {   // 2〜4 個の塊。1 なら細い辺でつなぎ、4 なら非連結のまま
            int c = 2 + rng() % 3;
            vector<int> comp(n);
            for (auto& x : comp) x = rng() % c;
            int inner = 10 + rng() % 40, cross = type == 1 ? 1 + rng() % 6 : 0;
            for (int i = 0; i < inner; i++) {
                int u = rng() % n, v = rng() % n;
                if (comp[u] == comp[v]) es.emplace_back(u, v, wt() + (type == 1 ? W : 0));
            }
            for (int i = 0; i < cross; i++) {
                int u = rng() % n, v = rng() % n;
                if (comp[u] != comp[v]) es.emplace_back(u, v, wt());
            }
        } else if (type == 2) {   // パス・閉路・スター
            int k = rng() % 3;
            for (int i = 1; i < n; i++) es.emplace_back(k == 2 ? p[0] : p[i - 1], p[i], wt());
            if (k == 1 && n >= 2) es.emplace_back(p[n - 1], p[0], wt());
        } else if (type == 3) {   // 完全グラフ (半分は同じ重み)
            ll c = wt();
            bool same = rng() % 2;
            for (int u = 0; u < n; u++)
                for (int v = u + 1; v < n; v++) es.emplace_back(u, v, same ? c : wt());
        } else if (type == 5) {   // 格子 (最後の行は欠けることがある)
            int w = 2 + rng() % 2;
            for (int i = 0; i < n; i++) {
                if (i % w + 1 < w && i + 1 < n) es.emplace_back(p[i], p[i + 1], wt());
                if (i + w < n) es.emplace_back(p[i], p[i + w], wt());
            }
        } else {   // 木 + 少しの辺
            for (int i = 1; i < n; i++) es.emplace_back(p[rng() % i], p[i], wt());
            int k = rng() % 5;
            for (int i = 0; i < k; i++) es.emplace_back(rng() % n, rng() % n, wt());
        }
        if (n > 0 && rng() % 3 == 0) {   // 自己ループと多重辺を足す
            int v = rng() % n;
            es.emplace_back(v, v, wt());
            es.push_back(es[rng() % es.size()]);
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v, w] : es) printf("%d %d %lld\n", u, v, w);
    }
}
