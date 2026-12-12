// 使い方: gen <seed>
// 出力: T / 各ケース「n root m dir q / u v (m 行) / u v k (q 行)」 (0-indexed)
//       dir = 1 なら辺は親から子への有向辺。m < n - 1 なら森
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 12;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        // 0: 小さい木で全クエリ (n = 0 も出る), 1: 20 頂点まで, 2: 2000 頂点まで
        int type = t < 6 ? 0 : t < 10 ? 1 : 2;
        int n = type == 0 ? rng() % 8 : 1 + rng() % (type == 1 ? 20 : 2000);
        vector<int> perm(n), par(n, -1);
        iota(perm.begin(), perm.end(), 0);
        if (rng() % 4) shuffle(perm.begin(), perm.end(), rng);
        // 0: ランダム, 1: パス, 2: パスに近い, 3: スター, 4: 二分木, 5: パスの先にスター, 6: √n 本くらいの長い枝
        int mode = rng() % 7, b = max(1, (int)sqrt(n));
        bool forest = rng() % 5 == 0, dir = rng() % 4 == 0;
        for (int i = 1; i < n; i++) {
            if (mode == 0) par[i] = rng() % i;
            if (mode == 1) par[i] = i - 1;
            if (mode == 2) par[i] = max(0, i - 1 - (int)(rng() % 3));
            if (mode == 3) par[i] = 0;
            if (mode == 4) par[i] = (i - 1) / 2;
            if (mode == 5) par[i] = min(i - 1, n / 2);
            if (mode == 6) par[i] = i % b ? i - 1 : rng() % i;
            if (forest && rng() % max(2, n / 2) == 0) par[i] = -1;
        }
        vector<pair<int, int>> es;
        for (int i = 1; i < n; i++) {
            if (par[i] < 0) continue;
            int u = perm[par[i]], v = perm[i];
            if (!dir && rng() % 2) swap(u, v);
            es.emplace_back(u, v);
        }
        shuffle(es.begin(), es.end(), rng);
        int root = n == 0 ? 0 : dir || rng() % 2 ? perm[0] : rng() % n;
        vector<array<int, 3>> qs;
        if (type == 0) {
            for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) for (int k = -1; k <= n; k++) qs.push_back({u, v, k});
        } else {
            int w = rng() % 2 ? n + 2 : min(n + 2, 20);
            for (int i = 0; i < 300; i++) qs.push_back({(int)(rng() % n), (int)(rng() % n), (int)(rng() % w) - 1});
        }
        printf("%d %d %d %d %d\n", n, root, (int)es.size(), (int)dir, (int)qs.size());
        for (auto [u, v] : es) printf("%d %d\n", u, v);
        for (auto [u, v, k] : qs) printf("%d %d %d\n", u, v, k);
    }
}
