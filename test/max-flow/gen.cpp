// 使い方: gen <seed>
// 出力: T / 各ケース「n m s t L / from to cap (m 行)」
// 自己ループ・多重辺・容量 0 も出す。容量は小さい値か 10^12 程度の大きい値
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 2 + rng() % 7, m = rng() % 17;
        int s = rng() % n, t = rng() % (n - 1);
        if (t >= s) t++;
        bool big = rng() % 4 == 0;
        long long capmax = big ? 1000000000000LL : 5;
        vector<array<long long, 3>> es(m);
        long long tot = 0;
        for (auto& e : es) {
            e[0] = rng() % n, e[1] = rng() % n, e[2] = rng() % (capmax + 1);
            tot += e[2];
        }
        long long L = rng() % (tot + 2);
        printf("%d %d %d %d %lld\n", n, m, s, t, L);
        for (auto& e : es) printf("%lld %lld %lld\n", e[0], e[1], e[2]);
    }
}
