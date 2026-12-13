// ブルートフォース: 各数を列挙し、Miller–Rabin で素数判定を行う
#include <bits/stdc++.h>
using namespace std;

// mod mul using 128‑bit to avoid overflow
static inline long long mod_mul(long long a, long long b, long long mod) {
    return (__int128)a * b % mod;
}

// mod pow
static long long mod_pow(long long a, long long e, long long mod) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = mod_mul(r, a, mod);
        a = mod_mul(a, a, mod);
        e >>= 1;
    }
    return r;
}

// deterministic Miller-Rabin for n < 2^64
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL, 31LL, 37LL}) {
        if (n % p == 0) return n == p;
    }
    long long d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    // bases sufficient for n < 3,474,749,660,383
    for (long long a : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL}) {
        if (a % n == 0) continue;
        long long x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (long long r = 1; r < s; ++r) {
            x = mod_mul(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long L, R;
        cin >> L >> R;          // 空白行はスキップされる
        vector<long long> primes;
        for (long long n = L; n < R; ++n) {
            if (isPrime(n)) primes.push_back(n);
        }
        if (primes.empty()) {
            cout << '\n';
        } else {
            for (size_t i = 0; i < primes.size(); ++i) {
                if (i) cout << ' ';
                cout << primes[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
