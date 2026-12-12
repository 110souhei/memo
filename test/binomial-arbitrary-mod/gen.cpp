// 使い方: gen <seed>
// 出力: T / 各ケース「m q / クエリ q 行 (n k)」。0 <= n <= 10^18、k は範囲外も混ぜる
// type 0: n <= 200、type 1: n <= 10^5、type 2: n <= 10^18。m > 10^6 は type 0, 1 だけ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); };
    vector<int> small = {1, 2, 3, 4, 5, 7, 8, 9, 16, 25, 27, 32, 49, 64, 97, 81, 128, 1009, 6, 12, 24, 36, 72, 100, 720, 5040};
    vector<int> mid = {510510, 524288, 531441, 720720, 999983, 999999, 1000000, 262144 * 3, 997 * 997};
    vector<int> big = {1000000007, 1 << 30, 1000000000, 2147483647, 1162261467, 46337 * 46337, 2000000014};
    int T = 12;
    printf("%d\n", T);
    while (T--) {
        int type = rnd(0, 2), w = rnd(0, 9), m;
        if (w < 5) m = small[rng() % small.size()];
        else if (w < 7) m = rnd(1, 300);
        else if (w < 8) m = mid[rng() % mid.size()];
        else if (w < 9 || type == 2) m = rnd(1, 1000000);
        else m = rng() % 2 ? big[rng() % big.size()] : (int)rnd(1, 2147483647);

        // k の桁を n の桁以下にする素数 (m の素因数から選ぶ)。繰り上がりが少なく、0 でない答えが増える
        vector<int> ps;
        for (int p = 2, x = m; x > 1; p++) {
            if ((long long)p * p > x) p = x;
            if (x % p == 0) ps.push_back(p);
            while (x % p == 0) x /= p;
            if (x == 1) break;
        }
        int q = 40;
        printf("%d %d\n", m, q);
        long long lim = type == 0 ? 200 : type == 1 ? 100000 : 1000000000000000000;
        while (q--) {
            long long n = type == 2 && rng() % 4 == 0 ? lim - rnd(0, 3) : rnd(0, lim), k;
            int z = rnd(0, 9);
            if (z == 0) k = rnd(-3, 3);
            else if (z == 1) k = n + rnd(-3, 3);
            else if (z <= 3) k = rnd(0, n);
            else if (z <= 5 || ps.empty()) {
                k = min(n, rnd(0, 100));
                if (rng() % 2) k = n - k;
            } else {
                int p = ps[rng() % ps.size()], up = rnd(0, 3);
                k = 0;
                for (__int128 b = 1; b <= n; b *= p) {
                    int d = n / (long long)b % p;
                    long long c = rng() % 20 < (unsigned)up ? rng() % p : rng() % (d + 1);
                    if (k + c * b <= n) k += c * b;
                }
            }
            printf("%lld %lld\n", n, k);
        }
    }
}
