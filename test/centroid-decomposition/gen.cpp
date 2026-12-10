// 使い方: gen <seed>
// 出力: T / 各ケース「n m / 辺 (u v) m 行」。森 (ランダム・パス・スター・いもむし)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 40, type = rng() % 4;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        vector<pair<int, int>> es;
        for (int i = 1; i < n; i++) {
            int p;
            if (type == 0) p = rng() % i;
            else if (type == 1) p = i - 1;
            else if (type == 2) p = 0;
            else p = i < 3 ? i - 1 : (rng() % 2 ? i - 1 : rng() % i);
            if (rng() % 15 == 0) continue;   // ときどき辺を抜いて森にする
            es.emplace_back(perm[p], perm[i]);
        }
        shuffle(es.begin(), es.end(), rng);
        printf("%d %d\n", n, (int)es.size());
        for (auto [u, v] : es) printf("%d %d\n", u, v);
    }
}
