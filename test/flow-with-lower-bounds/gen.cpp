// 使い方: gen <seed>
// 出力: T / 各ケース「n m s t K / b_0 ... b_{n-1} / from to lo hi (m 行)」
// sol と naive は lo, hi, b を K 倍して解く (K = 1 か 10^12)。
// 自己ループ・多重辺・lo = hi・lo = 0・負の lo・lo > hi・s = t・n = 1・m = 0 を含む
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 2 + rng() % 4, m = 1 + rng() % 6;
        if (rng() % 15 == 0) n = 1;
        if (rng() % 15 == 0) m = 0;
        int s = rng() % n, t = rng() % n;
        if (n > 1 && rng() % 6 != 0) {
            while (t == s) t = rng() % n;
        }
        long long K = rng() % 5 == 0 ? 1000000000000LL : 1;
        vector<array<int, 4>> es(m);
        for (auto& e : es) {
            e[0] = rng() % n, e[1] = rng() % n;
            int r = rng() % 10;
            e[2] = r < 5 ? 0 : r < 9 ? 1 + rng() % 3 : -(int)(1 + rng() % 3);
            e[3] = e[2] + rng() % 4;
            if (rng() % 30 == 0) e[3] = e[2] - 1;
        }
        // b: ランダムな流し方から作る (実行可能) か、それを崩す
        vector<int> b(n, 0);
        for (auto& e : es) {
            int x = e[3] >= e[2] ? e[2] + rng() % (e[3] - e[2] + 1) : e[2];
            b[e[0]] += x, b[e[1]] -= x;
        }
        int r = rng() % 4;
        if (r == 1 && n > 1) {
            int u = rng() % n, v = rng() % n;
            b[u]++, b[v]--;
        } else if (r == 2) {
            b[rng() % n] += rng() % 2 ? 1 : -1;
        } else if (r == 3) {
            for (auto& x : b) x = (int)(rng() % 5) - 2;
        }
        printf("%d %d %d %d %lld\n", n, m, s, t, K);
        for (int v = 0; v < n; v++) printf("%d%c", b[v], v + 1 == n ? '\n' : ' ');
        for (auto& e : es) printf("%d %d %d %d\n", e[0], e[1], e[2], e[3]);
    }
}
