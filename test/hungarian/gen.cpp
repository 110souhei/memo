// 使い方: gen <seed>
// 出力: T / 各ケース「n m / n 行 m 列のコスト行列」(n <= m)
// 値の範囲は ケースごとに [-3, 3] (同じ値が多い)、全部同じ値、[0, 10^9]、[-10^9, 10^9]、[-10^17, 10^17] から選ぶ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int n, m;
        if (tc == 0) n = 0, m = rng() % 8;
        else if (tc == 1) n = 1, m = 1 + rng() % 7;
        else {
            m = 1 + rng() % 7;
            n = rng() % 3 == 0 ? m : (int)(rng() % (m + 1));
        }
        int kind = rng() % 5;
        long long lo, hi;
        if (kind == 0) lo = -3, hi = 3;
        else if (kind == 1) lo = hi = (long long)(rng() % 21) - 10;
        else if (kind == 2) lo = 0, hi = 1000000000;
        else if (kind == 3) lo = -1000000000, hi = 1000000000;
        else lo = -100000000000000000LL, hi = 100000000000000000LL;
        printf("%d %d\n", n, m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                long long x = lo + (long long)(rng() % (unsigned long long)(hi - lo + 1));
                printf("%lld%c", x, j + 1 == m ? '\n' : ' ');
            }
        }
    }
}
