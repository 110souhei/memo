template <int MOD>
struct ModInt {
  static_assert(1 <= MOD, "MOD must be positive");

 private:
  static constexpr unsigned int umod = MOD;
  unsigned int x;

 public:
  constexpr ModInt() : x(0) {}

  template <typename T, enable_if_t<is_integral_v<T>, int> = 0>
  constexpr ModInt(T v) : x(0) {
    if constexpr (is_signed_v<T>) {
      long long r = (long long)(v % MOD);
      if (r < 0) r += MOD;
      x = (unsigned int)r;
    } else {
      x = (unsigned int)(v % umod);
    }
  }

  static constexpr int get_mod() { return MOD; }

  constexpr int val() const { return (int)x; }

  constexpr ModInt &operator+=(const ModInt &r) {
    x += r.x;
    if (x >= umod) x -= umod;
    return *this;
  }

  constexpr ModInt &operator-=(const ModInt &r) {
    x += umod - r.x;
    if (x >= umod) x -= umod;
    return *this;
  }

  constexpr ModInt &operator*=(const ModInt &r) {
    x = (unsigned int)((unsigned long long)x * r.x % umod);
    return *this;
  }

  constexpr ModInt &operator/=(const ModInt &r) { return *this *= r.inv(); }

  constexpr ModInt operator+() const { return *this; }

  constexpr ModInt operator-() const {
    ModInt res;
    res.x = (x == 0 ? 0 : umod - x);
    return res;
  }

  constexpr ModInt pow(long long n) const {
    ModInt a = *this, res = 1;
    unsigned long long e = n;
    if (n < 0) {
      a = a.inv();
      e = 0ULL - e;
    }
    for (; e > 0; e >>= 1) {
      if (e & 1) res *= a;
      a *= a;
    }
    return res;
  }

  constexpr ModInt inv() const {
    long long a = x, b = MOD, u = 1, v = 0;
    while (b) {
      long long t = a / b, na = a - t * b, nu = u - t * v;
      a = b, b = na;
      u = v, v = nu;
    }
    return ModInt(u);
  }

  friend constexpr ModInt operator+(ModInt l, const ModInt &r) { return l += r; }
  friend constexpr ModInt operator-(ModInt l, const ModInt &r) { return l -= r; }
  friend constexpr ModInt operator*(ModInt l, const ModInt &r) { return l *= r; }
  friend constexpr ModInt operator/(ModInt l, const ModInt &r) { return l /= r; }

  friend constexpr bool operator==(const ModInt &l, const ModInt &r) {
    return l.x == r.x;
  }
  friend constexpr bool operator!=(const ModInt &l, const ModInt &r) {
    return l.x != r.x;
  }

  friend istream &operator>>(istream &is, ModInt &a) {
    long long v;
    if (is >> v) a = ModInt(v);
    return is;
  }
  friend ostream &operator<<(ostream &os, const ModInt &a) {
    return os << a.val();
  }
};

using mint = ModInt<998244353>;
