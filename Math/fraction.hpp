// Exact rational number Fraction with long long numerator and denominator, always reduced
inline ll floor_div(ll a, ll b) {
    if (b < 0) a = -a, b = -b;
    return a >= 0 ? a / b : -(( -a + b - 1 ) / b);
}

inline ll ceil_div(ll a, ll b) {
    if (b < 0) a = -a, b = -b;
    return a >= 0 ? (a + b - 1) / b : -((-a) / b);
}

struct Fraction {
    ll num, den;                     // numerator and denominator
    // constructor
    Fraction(ll n = 0, ll d = 1) { normalize(n, d); }

    // addition
    Fraction operator+(const Fraction& r) const {
        __int128 n = (__int128)num * r.den + (__int128)r.num * den;
        __int128 d = (__int128)den * r.den;
        return from_raw(n, d);
    }
    // subtraction
    Fraction operator-(const Fraction& r) const {
        __int128 n = (__int128)num * r.den - (__int128)r.num * den;
        __int128 d = (__int128)den * r.den;
        return from_raw(n, d);
    }
    // multiplication
    Fraction operator*(const Fraction& r) const {
        __int128 n = (__int128)num * r.num;
        __int128 d = (__int128)den * r.den;
        return from_raw(n, d);
    }
    // division
    Fraction operator/(const Fraction& r) const {
        assert(r.num != 0);
        __int128 n = (__int128)num * r.den;
        __int128 d = (__int128)den * r.num;
        return from_raw(n, d);
    }
    // unary minus
    Fraction operator-() const { return Fraction(-num, den); }

    // equality
    bool operator==(const Fraction& r) const { return num == r.num && den == r.den; }
    bool operator!=(const Fraction& r) const { return !(*this == r); }

    // comparison
    bool operator<(const Fraction& r) const {
        return (__int128)num * r.den < (__int128)r.num * den;
    }
    bool operator<=(const Fraction& r) const { return (*this < r) || (*this == r); }
    bool operator>(const Fraction& r) const { return r < *this; }
    bool operator>=(const Fraction& r) const { return !(*this < r); }

    // floor, ceil, to_double
    ll floor() const { return floor_div(num, den); }
    ll ceil() const { return ceil_div(num, den); }
    double to_double() const { return static_cast<double>(num) / static_cast<double>(den); }

private:
    // normalize numerator/denominator, denominator > 0, reduced
    void normalize(ll n, ll d) {
        assert(d != 0);
        if (d < 0) { n = -n; d = -d; }
        if (n == 0) { num = 0; den = 1; return; }
        ll g = std::gcd(std::llabs(n), d);
        num = n / g;
        den = d / g;
    }

    // construct from raw __int128 values, then reduce once
    static Fraction from_raw(__int128 n, __int128 d) {
        assert(d != 0);
        if (d < 0) { n = -n; d = -d; }
        if (n == 0) return Fraction(0, 1);
        // gcd on 128-bit
        auto abs128 = []( __int128 x ) { return x >= 0 ? x : -x; };
        __int128 a = abs128(n), b = abs128(d);
        while (b) { __int128 t = a % b; a = b; b = t; }
        __int128 g = a;
        n /= g; d /= g;
        return Fraction((ll)n, (ll)d);
    }
};

// ----------------------------------------------------------------------
// Operations with long long
// ----------------------------------------------------------------------
inline Fraction operator+(const Fraction& a, long long b) { return a + Fraction(b, 1); }
inline Fraction operator+(long long a, const Fraction& b) { return Fraction(a, 1) + b; }

inline Fraction operator-(const Fraction& a, long long b) { return a - Fraction(b, 1); }
inline Fraction operator-(long long a, const Fraction& b) { return Fraction(a, 1) - b; }

inline Fraction operator*(const Fraction& a, long long b) { return a * Fraction(b, 1); }
inline Fraction operator*(long long a, const Fraction& b) { return Fraction(a, 1) * b; }

inline Fraction operator/(const Fraction& a, long long b) { return a / Fraction(b, 1); }
inline Fraction operator/(long long a, const Fraction& b) { return Fraction(a, 1) / b; }

// comparison with long long
inline bool operator==(const Fraction& a, long long b) { return a == Fraction(b, 1); }
inline bool operator==(long long a, const Fraction& b) { return Fraction(a, 1) == b; }

inline bool operator!=(const Fraction& a, long long b) { return a != Fraction(b, 1); }
inline bool operator!=(long long a, const Fraction& b) { return Fraction(a, 1) != b; }

inline bool operator<(const Fraction& a, long long b) { return a < Fraction(b, 1); }
inline bool operator<(long long a, const Fraction& b) { return Fraction(a, 1) < b; }

inline bool operator<=(const Fraction& a, long long b) { return a <= Fraction(b, 1); }
inline bool operator<=(long long a, const Fraction& b) { return Fraction(a, 1) <= b; }

inline bool operator>(const Fraction& a, long long b) { return a > Fraction(b, 1); }
inline bool operator>(long long a, const Fraction& b) { return Fraction(a, 1) > b; }

inline bool operator>=(const Fraction& a, long long b) { return a >= Fraction(b, 1); }
inline bool operator>=(long long a, const Fraction& b) { return Fraction(a, 1) >= b; }
