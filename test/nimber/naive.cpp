#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

// 2 通りの愚直解。
// (1) 64 未満: mex による定義 a ⊗ b = mex{ (a' ⊗ b) ⊕ (a ⊗ b') ⊕ (a' ⊗ b') : a' < a, b' < b }
// (2) 一般: F = 2^(2^k) について F ⊗ F = F ⊕ F/2、異なる F たちの積は普通の積、だけを使う。
//     2^i ⊗ 2^j を i, j の共通ビットで再帰して表にし、積はビットの組ごとの XOR
const int S = 64;
u64 M[S][S];
u64 Pw[64][64];
bool done_[64][64];

u64 mul_big(u64 a, u64 b);
u64 pw2(int i, int j) {
    if (done_[i][j]) return Pw[i][j];
    u64 res;
    if (!(i & j)) {
        res = 1ULL << (i | j);
    } else {
        int k = 31 - __builtin_clz(i & j);
        u64 F = 1ULL << (1 << k);
        // 2^i ⊗ 2^j = F ⊗ F ⊗ (2^i' ⊗ 2^j') = (F ⊕ F/2) ⊗ X
        u64 X = pw2(i ^ (1 << k), j ^ (1 << k));
        res = mul_big(F ^ (F >> 1), X);
    }
    done_[i][j] = true;
    return Pw[i][j] = res;
}
u64 mul_big(u64 a, u64 b) {
    u64 r = 0;
    for (int i = 0; i < 64; i++) if (a >> i & 1)
        for (int j = 0; j < 64; j++) if (b >> j & 1) r ^= pw2(i, j);
    return r;
}
u64 mul(u64 a, u64 b) {
    if (a < S && b < S) return M[a][b];
    return mul_big(a, b);
}
u64 pw(u64 a, u64 n) {
    u64 r = 1;
    while (n) {
        if (n & 1) r = mul(r, a);
        a = mul(a, a);
        n >>= 1;
    }
    return r;
}
int main() {
    for (int a = 0; a < S; a++) for (int b = 0; b < S; b++) {
        vector<bool> seen(1024);
        for (int x = 0; x < a; x++) for (int y = 0; y < b; y++) seen[M[x][b] ^ M[a][y] ^ M[x][y]] = true;
        int m = 0;
        while (seen[m]) m++;
        M[a][b] = m;
    }
    for (int a = 0; a < S; a++) for (int b = 0; b < S; b++)
        if (M[a][b] != mul_big(a, b)) { puts("BAD naive"); return 0; }
    int T;
    scanf("%d", &T);
    while (T--) {
        int ty;
        u64 a, b;
        scanf("%d %llu %llu", &ty, &a, &b);
        u64 r;
        if (ty == 0) r = mul(a, b);
        else if (ty == 1) r = pw(a, b);
        else if (ty == 2) r = pw(a, ~0ULL - 1);  // 乗法群の位数は 2^64 - 1
        else if (ty == 3) r = mul(a, pw(b, ~0ULL - 1));
        else r = pw(a, 1ULL << 63);  // x -> x^2 の逆写像
        printf("%llu\n", r);
    }
}
