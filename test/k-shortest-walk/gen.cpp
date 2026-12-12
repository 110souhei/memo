// 使い方: gen <seed>
// 出力: T / 各ケース「type N M s t K / 辺 (u v c) M 行」。type 0: 有向、1: 無向
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        bool big = tc % 10 == 9;
        int N = 1 + rng() % (big ? 40 : 7), M = rng() % (big ? 150 : 15), K = rng() % (big ? 300 : 40);
        int type = rng() % 4 == 0;
        // 辺の張り方 0: ランダム、1: DAG (歩道が有限個)、2: パスと少しの辺、3: 閉路と少しの辺、4: 多重辺ばかり
        int shape = rng() % 5;
        // 重み 0: すべて 0、1: 0 か 1、2: 小さい、3: int の大きい値、4: int を超える値
        int w = rng() % 5;
        auto cost = [&]() -> long long {
            if (w == 0) return 0;
            if (w == 1) return rng() % 2;
            if (w == 2) return rng() % 10;
            if (w == 3) return 1000000000 + rng() % 1000000000;
            return rng() % 1000000000000000LL;
        };
        vector<array<long long, 3>> es;
        if (shape == 2) for (int i = 0; i + 1 < N; i++) es.push_back({i, i + 1, cost()});
        if (shape == 3) for (int i = 0; i < N; i++) es.push_back({i, (i + 1) % N, cost()});
        if (shape >= 2 && shape <= 3) M = rng() % 4;
        for (int i = 0; i < M; i++) {
            int u = rng() % N, v = rng() % N;   // 自己ループ・多重辺あり
            if (shape == 1 && u == v) continue;
            if (shape == 1 && u > v) swap(u, v);
            if (shape == 4) u = min<int>(u, rng() % 3), v = min<int>(v, rng() % 3);
            es.push_back({u, v, cost()});
        }
        vector<int> id(N);
        iota(id.begin(), id.end(), 0);
        int s = rng() % N, t = rng() % N;
        if (rng() % 3) s = 0, t = N - 1;
        if (rng() % 8 == 0) t = s;
        shuffle(id.begin(), id.end(), rng);
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d %d %d %d %d\n", type, N, (int)es.size(), id[s], id[t], K);
        for (auto [u, v, c] : es) printf("%d %d %lld\n", id[u], id[v], c);
    }
}
