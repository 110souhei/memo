struct Nimber {
    using u16 = unsigned short;
    using u32 = unsigned int;
    using u64 = unsigned long long;
    u64 x;
    Nimber(u64 x = 0) : x(x) {}
    Nimber& operator+=(const Nimber& r) { x ^= r.x; return *this; }
    Nimber& operator-=(const Nimber& r) { x ^= r.x; return *this; }
    Nimber& operator*=(const Nimber& r) { x = mul64(x, r.x); return *this; }
    Nimber& operator/=(const Nimber& r) { return *this *= r.inv(); }
    Nimber operator-() const { return *this; }
    friend Nimber operator+(Nimber l, const Nimber& r) { return l += r; }
    friend Nimber operator-(Nimber l, const Nimber& r) { return l -= r; }
    friend Nimber operator*(Nimber l, const Nimber& r) { return l *= r; }
    friend Nimber operator/(Nimber l, const Nimber& r) { return l /= r; }
    friend bool operator==(const Nimber& l, const Nimber& r) { return l.x == r.x; }
    friend bool operator!=(const Nimber& l, const Nimber& r) { return l.x != r.x; }
    friend ostream& operator<<(ostream& os, const Nimber& a) { return os << a.x; }
    friend istream& operator>>(istream& is, Nimber& a) { return is >> a.x; }
    Nimber pow(u64 n) const {
        Nimber a = *this, res = 1;
        while (n) {
            if (n & 1) res *= a;
            if (n >>= 1) a *= a;
        }
        return res;
    }
    Nimber inv() const {
        assert(x != 0);  // NDEBUG なら 0 を返す
        return inv64(x);
    }
    Nimber sqrt() const { return sqrt64(x); }

  private:
    // 2^16 未満の nimber は体 F_{2^16} をなす。その元を生成元 G のべき G^i で表す (lg, ex)。
    // lg[0] = ZERO は ex の 0 で埋めた領域を指すので、0 との積も分岐なしで 0 になる
    static constexpr u32 G = 258, ZERO = 131071;
    struct Table {
        u32 lg[1 << 16], l15, l15sq;  // l15 = log(2^15), l15sq = log(2^15 ⊗ 2^15)
        u16 ex[1 << 18];
        Table() {
            u32 m[16], v = 1;
            rep(i, 16) m[i] = naive(1u << i, G, 16);
            rep(i, 65535) {
                ex[i] = ex[i + 65535] = v, lg[v] = i;
                u32 w = 0;
                rep(j, 16) if (v >> j & 1) w ^= m[j];
                v = w;
            }
            lg[0] = ZERO;
            l15 = lg[1 << 15], l15sq = l15 * 2 % 65535;
        }
        // 表を作るためだけの素朴な積 (a, b < 2^w)
        static u32 naive(u32 a, u32 b, int w) {
            if (w == 1) return a & b;
            int h = w / 2;
            u32 m = (1u << h) - 1, a0 = a & m, a1 = a >> h, b0 = b & m, b1 = b >> h;
            u32 p = naive(a0, b0, h), q = naive(a1, b1, h), r = naive(a0 ^ a1, b0 ^ b1, h);
            return (r ^ p) << h | (p ^ naive(q, 1u << (h - 1), h));
        }
    };
    static inline Table t;  // プログラム開始時 (main の前) に作られる

    static u32 mul16(u32 a, u32 b) { return t.ex[t.lg[a] + t.lg[b]]; }
    // 2^16 ⊗ 2^16 = 2^16 ⊕ 2^15 を使った Karatsuba
    static u32 mul32(u32 a, u32 b) {
        u32 a0 = a & 65535, a1 = a >> 16, b0 = b & 65535, b1 = b >> 16;
        u32 p = mul16(a0, b0), q = mul16(a1, b1), r = mul16(a0 ^ a1, b0 ^ b1);
        return (r ^ p) << 16 | (p ^ t.ex[t.lg[q] + t.l15]);
    }
    // a ⊗ 2^31 (2^31 = 2^15 ⊗ 2^16)
    static u32 mul_c31(u32 a) {
        u32 a0 = a & 65535, a1 = a >> 16;
        return (u32)t.ex[t.lg[a0 ^ a1] + t.l15] << 16 | t.ex[t.lg[a1] + t.l15sq];
    }
    // 2^32 ⊗ 2^32 = 2^32 ⊕ 2^31
    static u64 mul64(u64 a, u64 b) {
        u32 a0 = a, a1 = a >> 32, b0 = b, b1 = b >> 32;
        u32 p = mul32(a0, b0), q = mul32(a1, b1), r = mul32(a0 ^ a1, b0 ^ b1);
        return (u64)(r ^ p) << 32 | (p ^ mul_c31(q));
    }
    // a = a1 X + a0 (X^2 = X + c) の逆元は (a1 X + a0 ⊕ a1) / (a0 (a0 ⊕ a1) ⊕ c a1^2)。0 には 0 を返す
    static u32 inv32(u32 a) {
        u32 a0 = a & 65535, a1 = a >> 16, n = mul16(a0, a0 ^ a1) ^ mul16(mul16(a1, a1), 1 << 15);
        if (!n) return 0;
        u32 ln = 65535 - t.lg[n];
        return (u32)t.ex[t.lg[a1] + ln] << 16 | t.ex[t.lg[a0 ^ a1] + ln];
    }
    static u64 inv64(u64 a) {
        u32 a0 = a, a1 = a >> 32;
        u32 n = inv32(mul32(a0, a0 ^ a1) ^ mul_c31(mul32(a1, a1)));
        return (u64)mul32(a1, n) << 32 | mul32(a0 ^ a1, n);
    }
    // (b1 X + b0)^2 = b1^2 X + (b0^2 ⊕ c b1^2)
    static u32 sqrt16(u32 a) {
        if (!a) return 0;
        u32 l = t.lg[a];
        return t.ex[(l & 1 ? l + 65535 : l) >> 1];
    }
    static u32 sqrt32(u32 a) {
        u32 a0 = a & 65535, a1 = a >> 16;
        return sqrt16(a1) << 16 | sqrt16(a0 ^ t.ex[t.lg[a1] + t.l15]);
    }
    static u64 sqrt64(u64 a) {
        u32 a0 = a, a1 = a >> 32;
        return (u64)sqrt32(a1) << 32 | sqrt32(a0 ^ mul_c31(a1));
    }
};
