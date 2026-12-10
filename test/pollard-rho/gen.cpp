// 使い方: gen <seed>
// 出力: T / 各ケース「n k p_1 e_1 ... p_k e_k」 (答えの素因数分解も一緒に出す。解答は n だけ読む)
// n は素数を掛け合わせて作る。素数は試し割りで確かめたもの
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

bool trial(ull x) {
    if (x < 2) return false;
    for (ull p = 2; p * p <= x; p++) if (x % p == 0) return false;
    return true;
}

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto prime_near = [&](ull lo, ull hi) {
        while (true) {
            ull x = lo + rng() % (hi - lo);
            if (trial(x)) return x;
        }
    };
    int T = 20;
    printf("%d\n", T);
    for (int c = 0; c < T; c++) {
        map<ull, int> f;
        int mode = rng() % 5;
        if (mode == 0) {  // 小さい数 (1 を含む)
            ull x = 1 + rng() % 100000;
            for (ull p = 2; p * p <= x; p++) while (x % p == 0) f[p]++, x /= p;
            if (x > 1) f[x]++;
        } else if (mode == 1) {  // 10^9 前後の素数 2 つ (たまに同じ)
            ull p = prime_near(500000000, 1000000000), q = rng() % 4 ? prime_near(500000000, 1000000000) : p;
            f[p]++, f[q]++;
        } else if (mode == 2) {  // 10^12 前後の素数と小さい素数 (1 シードにつき 1 回だけ)
            ull p = c == 0 ? prime_near(100000000000ULL, 1000000000000ULL) : prime_near(1000, 1000000);
            f[p]++;
            if (rng() % 2) f[prime_near(2, 100000)]++;
        } else if (mode == 3) {  // 素数のべき
            ull p = prime_near(2, rng() % 2 ? 100 : 1000000);
            ull x = 1;
            while ((__int128)x * p <= (__int128)1000000000000000000LL && rng() % 4) x *= p, f[p]++;
            if (x == 1) f[p]++;
        } else {  // 小さめの素数をいくつか掛ける
            __int128 x = 1;
            while (true) {
                ull p = prime_near(2, rng() % 2 ? 1000 : 3000000);
                if (x * p > (__int128)1000000000000000000LL) break;
                x *= p, f[p]++;
            }
            if (f.empty()) f[2]++;
        }
        __int128 n = 1;
        for (auto [p, e] : f) for (int i = 0; i < e; i++) n *= p;
        printf("%lld %d", (ll)n, (int)f.size());
        for (auto [p, e] : f) printf(" %llu %d", p, e);
        printf("\n");
    }
}
