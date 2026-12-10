struct RollingHash {
    using u64 = unsigned long long;
    static constexpr u64 MOD = (1ULL << 61) - 1;

    static u64 mul(u64 a, u64 b) {
        __uint128_t c = (__uint128_t)a * b;
        u64 r = (u64)(c >> 61) + (u64)(c & MOD);
        return r >= MOD ? r - MOD : r;
    }

    static u64 add(u64 a, u64 b) {
        a += b;
        return a >= MOD ? a - MOD : a;
    }

    static u64 base() {
        static const u64 b = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (MOD - 2) + 2;
        return b;
    }

    // base^k (全オブジェクトで共有し、足りなければ伸ばす)
    static u64 pw(int k) {
        static vector<u64> p{1};
        while ((int)p.size() <= k) p.push_back(mul(p.back(), base()));
        return p[k];
    }

    // 長さ len1 でハッシュ h1 の列の後ろに、長さ len2 でハッシュ h2 の列をつなげたもののハッシュ
    static u64 concat(u64 h1, u64 h2, int len2) { return add(mul(h1, pw(len2)), h2); }

    vector<u64> h;

    template <typename S>
    explicit RollingHash(const S& s) {
        int n = s.size();
        h.assign(n + 1, 0);
        pw(n);
        u64 b = base();
        for (int i = 0; i < n; i++) h[i + 1] = add(mul(h[i], b), (u64)s[i] % MOD);
    }

    // [l, r) のハッシュ
    u64 get(int l, int r) const { return add(h[r], MOD - mul(h[l], pw(r - l))); }

    // this の [l1, r1) と b の [l2, r2) の最長共通接頭辞の長さ
    int lcp(const RollingHash& b, int l1, int r1, int l2, int r2) const {
        int lo = 0, hi = min(r1 - l1, r2 - l2) + 1;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (get(l1, l1 + mid) == b.get(l2, l2 + mid)) lo = mid;
            else hi = mid;
        }
        return lo;
    }
};
