// Lucy DP。floor(n / i) の形の全ての v について、v 以下の素数 p の p^K の和 (K = 0: 個数、K = 1: 和) を求める
template <typename T, int K>
struct LucyDP {
    long long n, sq;
    vector<T> lo, hi;   // lo[v]: v 以下の素数の和 (v <= sq)、hi[i]: n / i 以下の素数の和 (1 <= i <= sq)

    explicit LucyDP(long long n) : n(n) {
        sq = sqrtl((long double)n);
        while (sq * sq > n) sq--;
        while ((sq + 1) * (sq + 1) <= n) sq++;
        lo.assign(sq + 1, 0), hi.assign(sq + 1, 0);
        // 2 以上 v 以下の整数 k の k^K の和
        auto init = [](long long v) -> T {
            if constexpr (K == 0) return v - 1;
            else return (T)v * (v + 1) / 2 - 1;
        };
        for (long long v = 1; v <= sq; v++) lo[v] = init(v), hi[v] = init(n / v);
        for (long long p = 2; p <= sq; p++) {
            if (lo[p] == lo[p - 1]) continue;   // p は素数でない
            T c = lo[p - 1], fp = K == 0 ? 1 : p;
            long long q = p * p, m = min(sq, n / q), m1 = min(m, sq / p);
            // 最小の素因数が p の合成数を除く。値は v / p 以下の分から引く
            for (long long i = 1; i <= m1; i++) hi[i] -= fp * (hi[i * p] - c);
            for (long long i = m1 + 1; i <= m; i++) hi[i] -= fp * (lo[n / (i * p)] - c);
            for (long long v = sq; v >= q; v--) lo[v] -= fp * (lo[v / p] - c);
        }
    }

    // v 以下の素数の和。v は floor(n / i) の形か sqrt(n) 以下 (0 <= v <= n)
    T operator()(long long v) const { return v <= sq ? lo[v] : hi[n / v]; }
};

using PrimeCount = LucyDP<long long, 0>;
using PrimeSum = LucyDP<__int128, 1>;

// n 以下の素数の個数
long long prime_count(long long n) { return PrimeCount(n)(n); }

// n 以下の素数の和 (__int128 で正確に)
__int128 prime_sum(long long n) { return PrimeSum(n)(n); }
