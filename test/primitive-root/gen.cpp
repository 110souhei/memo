// 使い方: gen <seed>
// 出力: T / 各ケース「p x k q_1 e_1 ... q_k e_k」 (p は素数。p - 1 の素因数分解も一緒に出す)
// 大きい p は、素数を掛け合わせて p - 1 を作り、p が素数になるまで引き直す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

mt19937_64 rng;
ull rnd(ull lo, ull hi) { return lo + rng() % (hi - lo + 1); }  // [lo, hi]

ull mulm(ull a, ull b, ull m) { return (unsigned __int128)a * b % m; }
ull powm(ull a, ull e, ull m) {
    ull r = 1;
    for (; e; e >>= 1, a = mulm(a, a, m)) if (e & 1) r = mulm(r, a, m);
    return r;
}

// 37 以下の素数を底にした Miller-Rabin (2^64 未満で正しい)
bool prime(ull n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    int s = __builtin_ctzll(n - 1);
    for (ull b : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (b % n == 0) continue;
        ull x = powm(b, (n - 1) >> s, n);
        bool ok = x == 1;
        for (int i = 0; i < s; i++, x = mulm(x, x, n)) ok |= x == n - 1;
        if (!ok) return false;
    }
    return true;
}

ull random_prime(ull lo, ull hi) {
    while (true) {
        ull q = rnd(lo, hi);
        if (prime(q)) return q;
    }
}

// 試し割りで素因数分解
map<ull, int> trial(ull m) {
    map<ull, int> f;
    for (ull q = 2; q * q <= m; q++) while (m % q == 0) f[q]++, m /= q;
    if (m > 1) f[m]++;
    return f;
}

// 9 * 10^17 以上 10^18 以下の素数 p の p - 1
map<ull, int> large(int mode) {
    while (true) {
        map<ull, int> f;
        ull m = 1;
        auto add = [&](ull q) { f[q]++, m *= q; };
        add(2);
        if (mode == 1) add(random_prime(300000000, 1000000000));         // 10^9 前後の素数 2 つ
        if (mode == 2) for (int a = rnd(20, 50); a--;) add(2);            // 2 の冪が多い
        if (mode == 3) while (m < 1000000000000) add(random_prime(2, 1000));  // 小さい素数が多い
        if (mode == 4) while (m < 1000000000000) add(random_prime(2, 20));
        ull hi = 999999999999999999 / m;
        add(random_prime(hi - hi / 10, hi));
        if (prime(m + 1)) return f;
    }
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    vector<map<ull, int>> cs;
    for (int i = 0; i < 30; i++) cs.push_back(trial(random_prime(2, i < 5 ? 7 : 2999) - 1));
    for (ull p : {998244353ULL, 1000000007ULL, 469762049ULL, (1ULL << 61) - 1}) cs.push_back(trial(p - 1));
    for (int mode = 0; mode < 5; mode++) cs.push_back(large(mode));
    printf("%d\n", (int)cs.size());
    for (auto& f : cs) {
        // x = (乱数)^(p - 1 の約数) にして、位数をばらけさせる
        ull p = 1, d = 1;
        for (auto [q, e] : f) for (int i = 0, k = rng() % (e + 1); i < e; i++) p *= q, d *= i < k ? q : 1;
        p++;
        ll x = rng() % 8 ? powm(rnd(1, p - 1), d, p) : p - 1;
        if (rng() % 2) x += (ll)p * ((ll)rnd(0, 6) - 3);  // [0, p) の外や負の x
        printf("%llu %lld %d", p, x, (int)f.size());
        for (auto [q, e] : f) printf(" %llu %d", q, e);
        printf("\n");
    }
}
