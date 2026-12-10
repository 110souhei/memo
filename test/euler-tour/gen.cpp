// 使い方: gen <seed> [large]
// 出力: N M root / 辺 M 本 (u v w、無向)
// ランダムな木 (たまに余分な辺を足して木でないグラフにする)。large なら N = 5*10^5 の一本道
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    if (argc > 2 && string(argv[2]) == "large") {
        int n = 500000;
        printf("%d %d 0\n", n, n - 1);
        for (int i = 0; i + 1 < n; i++) printf("%d %d 1\n", i, i + 1);
        return 0;
    }
    int n = 1 + rng() % 40;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    vector<array<int, 3>> es;
    for (int i = 1; i < n; i++) es.push_back({perm[rng() % i], perm[i], (int)(rng() % 21) - 10});
    if (rng() % 4 == 0) {
        for (int k = 0; k < 5; k++) es.push_back({(int)(rng() % n), (int)(rng() % n), 1});
    }
    shuffle(es.begin(), es.end(), rng);
    printf("%d %d %d\n", n, (int)es.size(), (int)(rng() % n));
    for (auto [u, v, w] : es) printf("%d %d %d\n", u, v, w);
}
