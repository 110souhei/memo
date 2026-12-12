// [0, a + 1) を二分探索する。x^k は __int128 で a を超えた時点で打ち切る (x <= 1 は別に扱う)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;

// x^k <= a か
bool le(ull x, ull k, ull a) {
    if (x <= 1) return x <= a;
    u128 r = 1;
    for (ull i = 0; i < k; i++) {
        r *= x;
        if (r > a) return false;
    }
    return true;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        ull a, k;
        scanf("%llu %llu", &a, &k);
        u128 lo = 0, hi = (u128)a + 1;   // le(lo) は真、le(hi) は偽
        while (hi - lo > 1) {
            u128 mid = (lo + hi) / 2;
            (le((ull)mid, k, a) ? lo : hi) = mid;
        }
        printf("%llu\n", (ull)lo);
    }
}
