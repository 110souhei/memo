// File: String/rolling-hash-2d.hpp
// 2D rolling hash pattern matching (mod 2^61-1)
using u64 = unsigned long long;

u64 MOD = (1ULL << 61) - 1;

// mul modulo MOD using unsigned __int128
u64 mul(u64 a, u64 b) {
    __uint128_t t = (__uint128_t)a * b;
    u64 r = (u64)(t >> 61) + (u64)(t & MOD);
    return r >= MOD ? r - MOD : r;
}

// add modulo MOD
u64 add(u64 a, u64 b) {
    a += b;
    return a >= MOD ? a - MOD : a;
}

// random base generation
u64 random_base() {
    static std::mt19937_64 rng(
        std::chrono::steady_clock::now().time_since_epoch().count());
    return rng() % (MOD - 2) + 2;
}

// global bases
static const u64 B1 = random_base();
static const u64 B2 = random_base();

// power tables for B1 and B2
static std::vector<u64> pw1{1};
static std::vector<u64> pw2{1};

void ensure_pow1(int k) {
    while ((int)pw1.size() <= k) pw1.push_back(mul(pw1.back(), B1));
}

void ensure_pow2(int k) {
    while ((int)pw2.size() <= k) pw2.push_back(mul(pw2.back(), B2));
}

// Helper to detect placeholder '.' used for empty rows
inline int detect_width(const std::vector<std::string>& v, int rows) {
    if (rows == 0) return 0;
    const std::string& s = v[0];
    if (s.size() == 1 && s[0] == '.') return 0;
    return (int)s.size();
}

// 2D pattern matching
std::vector<std::pair<int, int>>
find_2d(const std::vector<std::string> &grid,
        const std::vector<std::string> &pat) {
    int H = grid.size();
    int W = detect_width(grid, H);               // corrected width handling
    int ph = pat.size();
    int pw = detect_width(pat, ph);               // corrected width handling
    std::vector<std::pair<int, int>> ans;

    // Handle empty pattern (zero rows or zero columns)
    if (ph == 0 || pw == 0) {
        if (H >= ph && W >= pw) {
            for (int r = 0; r <= H - ph; ++r)
                for (int c = 0; c <= W - pw; ++c)
                    ans.emplace_back(r, c);
        }
        return ans;
    }

    if (ph > H || pw > W) return ans;

    ensure_pow1(pw);
    ensure_pow2(ph - 1);

    // row hashes of grid: rh[r][c] = hash of grid[r][c..c+pw)
    int C = W - pw + 1;
    std::vector<std::vector<u64>> rh(H, std::vector<u64>(C));
    for (int r = 0; r < H; ++r) {
        std::vector<u64> pre(W + 1, 0);
        for (int i = 0; i < W; ++i) {
            pre[i + 1] = add(mul(pre[i], B1), (u64)grid[r][i] % MOD);
        }
        auto get_sub = [&](int l, int len) -> u64 {
            return add(pre[l + len], MOD - mul(pre[l], pw1[len]));
        };
        for (int c = 0; c < C; ++c) {
            rh[r][c] = get_sub(c, pw);
        }
    }

    // pattern row hashes
    std::vector<u64> pat_row(ph);
    for (int i = 0; i < ph; ++i) {
        std::vector<u64> pre(pw + 1, 0);
        for (int j = 0; j < pw; ++j) {
            pre[j + 1] = add(mul(pre[j], B1), (u64)pat[i][j] % MOD);
        }
        pat_row[i] = pre[pw];
    }

    // pattern hash (combine rows with B2)
    u64 pat_hash = 0;
    for (int i = 0; i < ph; ++i) {
        pat_hash = add(mul(pat_hash, B2), pat_row[i]);
    }

    // vertical hashing for each column
    for (int c = 0; c < C; ++c) {
        // initial hash for rows [0, ph)
        u64 cur = 0;
        for (int i = 0; i < ph; ++i) {
            cur = add(mul(cur, B2), rh[i][c]);
        }
        for (int r = 0; r <= H - ph; ++r) {
            if (cur == pat_hash) ans.emplace_back(r, c);
            if (r + ph < H) {
                u64 sub = mul(rh[r][c], pw2[ph - 1]); // rh[r] * B2^(ph-1)
                cur = add(cur, MOD - sub);           // cur - sub
                cur = mul(cur, B2);
                cur = add(cur, rh[r + ph][c]);
            }
        }
    }

    std::sort(ans.begin(), ans.end());
    return ans;
}
