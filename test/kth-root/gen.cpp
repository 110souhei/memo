// 使い方: gen <seed>
// 出力: T / 各行「a k」(0 <= a < 2^64, k >= 1)。0, 1, 2^64 - 1 などの端、x^k の前後 (x^k - 1, x^k, x^k + 1)、
// x^k が 2^64 にいちばん近い x、k >= 64 や非常に大きい k、小さい a を混ぜる
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const ull MX = ULLONG_MAX;
    vector<ull> edge = {0, 1, 2, 3, 4, 7, 8, 9, MX, MX - 1, 1ULL << 63, (1ULL << 63) - 1, (1ULL << 63) + 1,
                        1ULL << 32, (1ULL << 32) - 1, (1ULL << 32) + 1, 0xFFFFFFFE00000001ULL, 0xFFFFFFFE00000000ULL,
                        0xFFFFFFFE00000002ULL, 2642245ULL * 2642245ULL * 2642245ULL, 2642245ULL * 2642245ULL * 2642245ULL - 1, 2642245ULL * 2642245ULL * 2642245ULL + 1};
    auto rand_k = [&]() -> ull {
        int t = rng() % 10;
        if (t == 0) return vector<ull>{64, 65, 100, 1ULL << 63, MX}[rng() % 5];
        if (t <= 3) return 2 + rng() % 2;
        return 1 + rng() % 64;
    };
    // x^k (2^64 以上なら 2^64 を返す)
    auto power = [](ull x, ull k) -> unsigned __int128 {
        unsigned __int128 r = 1, lim = (unsigned __int128)1 << 64;
        for (ull i = 0; i < k && r < lim; i++) r = min(r * x, lim);
        return r;
    };
    vector<pair<ull, ull>> out;
    for (int i = 0; i < 100; i++) out.push_back({edge[rng() % edge.size()], rand_k()});
    for (int i = 0; i < 400; i++) {
        ull k = 2 + rng() % 63;
        // x^k < 2^64 となる最大の x
        ull lo = 1, hi = 1ULL << 32;
        while (hi - lo > 1) {
            ull mid = (lo + hi) / 2;
            (power(mid, k) < ((unsigned __int128)1 << 64) ? lo : hi) = mid;
        }
        ull x = rng() % 3 == 0 ? lo - rng() % min<ull>(lo, 3) : 1 + rng() % lo;
        ull v = (ull)power(x, k);
        out.push_back({v, k});
        out.push_back({v - 1, k});
        if (v != MX) out.push_back({v + 1, k});
    }
    for (int i = 0; i < 300; i++) out.push_back({rng() >> (rng() % 64), rand_k()});
    for (int i = 0; i < 200; i++) out.push_back({rng() % 300, 1 + rng() % 10});
    shuffle(out.begin(), out.end(), rng);
    printf("%d\n", (int)out.size());
    for (auto [a, k] : out) printf("%llu %llu\n", a, k);
}
