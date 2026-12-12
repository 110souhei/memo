// 使い方: gen <seed>
// 出力: T / 各ケース「n m r / 辺 (from to cost) m 行」
// 自己ループ、多重辺、負のコスト、根に入る辺、全域有向木がないグラフを含む
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int n = rnd(1, 6), r = rnd(0, n - 1), type = rnd(0, 5);
        vector<array<long long, 3>> es;
        if (type == 0) {
            // 縮約が入れ子になる: p[1] から順に隣と閉路を作り、根からの辺は高い
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), rng);
            r = p[0];
            for (int i = 1; i + 1 < n; i++) {
                es.push_back({p[i], p[i + 1], rnd(-2, 2)});
                es.push_back({p[rnd(i + 1, n - 1)], p[rnd(1, i)], i * 3 + rnd(0, 4)});
            }
            for (int i = 1; i < n; i++) {
                if (i == 1 || rnd(0, 1)) es.push_back({r, p[i], rnd(20, 40)});
            }
            for (int i = rnd(0, 3); i > 0; i--) es.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(-5, 40)});
        } else {
            int m = rnd(0, 18);
            long long lo = 0, hi = 10;
            if (type == 1) lo = -5, hi = 5;
            if (type == 2) lo = hi = rnd(-1, 1);                  // 全部同じコスト
            if (type == 3) lo = -1000000000, hi = 1000000000;     // int の端に近い値
            if (type == 4) lo = 0, hi = 2;
            for (int i = 0; i < m; i++) {
                long long c = rnd(lo, hi);
                if (type == 3 && rnd(0, 1)) c = rnd(0, 1) ? lo : hi;
                es.push_back({rnd(0, n - 1), rnd(0, n - 1), c});
            }
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d %d\n", n, (int)es.size(), r);
        for (auto [a, b, c] : es) printf("%lld %lld %lld\n", a, b, c);
    }
}
