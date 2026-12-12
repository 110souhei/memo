#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

// 入力: T, 続いて T 行の "種類 a b"
// 種類 0: a ⊗ b, 1: a^b, 2: a^{-1} (a != 0), 3: a / b (b != 0), 4: sqrt(a)
mt19937_64 rng;
u64 rnd(u64 n) { return rng() % n; }
int small_only;

u64 val() {
    if (small_only) return rnd(64);
    switch (rnd(12)) {
        case 0: return rnd(2);
        case 1: return rnd(64);
        case 2: return rnd(256);
        case 3: return rnd(1 << 16);
        case 4: return rng() >> 32;
        case 5: return 1ULL << rnd(64);
        case 6: {  // 2^(2^k) とその近く
            int k = rnd(6);
            u64 f = 1ULL << (1 << k);
            return f + rnd(5) - 2;
        }
        case 7: return ~0ULL - rnd(3);
        case 8: {  // 16 bit ごとに 0, 1, 2^15, 2^16-1, 乱数のどれか
            u64 v = 0;
            for (int i = 0; i < 4; i++) {
                u64 c[] = {0, 1, 0x8000, 0xffff, rng() & 0xffff};
                v |= c[rnd(5)] << (16 * i);
            }
            return v;
        }
        default: return rng();
    }
}
u64 expo() {
    switch (rnd(8)) {
        case 0: return rnd(3);
        case 1: return rnd(100);
        case 2: return ~0ULL - rnd(3);
        case 3: return 1ULL << rnd(64);
        case 4: return (1ULL << 32) - 1 + rnd(3) - 1;
        default: return rng();
    }
}
int main(int argc, char** argv) {
    int seed = atoi(argv[1]);
    rng.seed(seed);
    small_only = seed % 5 == 0;
    int T = seed % 7 == 1 ? 1 + rnd(5) : 1 + rnd(300);
    printf("%d\n", T);
    while (T--) {
        int ty = rnd(5);
        u64 a = val(), b = 0;
        if (ty == 0) b = val();
        if (ty == 1) b = expo();
        if (ty == 2) while (!a) a = val();
        if (ty == 3) do b = val(); while (!b);
        printf("%d %llu %llu\n", ty, a, b);
    }
}
