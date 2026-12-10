/**
 * 【要確認】このライブラリで解けるか確かめて [x] を付ける (問題の選定は Claude の推測)
 * [ ] ACL Practice Contest K - Range Affine Range Sum: https://atcoder.jp/contests/practice2/tasks/practice2_k
 * [ ] Library Checker - Range Affine Range Sum: https://judge.yosupo.jp/problem/range_affine_range_sum
 * [ ] Library Checker - Point Set Range Composite: https://judge.yosupo.jp/problem/point_set_range_composite
 * [ ] ABC357 D - 88888888: https://atcoder.jp/contests/abc357/tasks/abc357_d
 * [ ] ABC156 D - Bouquet: https://atcoder.jp/contests/abc156/tasks/abc156_d
 * [ ] AOJ NTL_1_B - べき乗: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=NTL_1_B
 *
 * @brief ModInt (法をコンパイル時に決める modint)
 * 説明: 値をつねに [0, MOD) に保ち、四則演算・累乗・逆元を mod MOD で計算する。
 *   == と != があるので、遅延セグ木 (lazy-segtree.cpp) の要素や作用素
 *   (pair<mint, mint> のアフィン変換など) にそのまま乗せられる。
 *   法はテンプレート引数で 1 <= MOD < 2^31。別名 mint = ModInt<998244353> を用意している。
 *   10^9+7 のときは using mint = ModInt<1000000007>; に書き換える (または別名を足す)。
 *   template/t.cpp のグローバル変数 mod とは無関係 (名前もぶつからない)。
 * 前提: 割り算 (/, /=, inv(), 負の指数の pow) は法が素数で、割る数が 0 でないこと。
 *   逆元は拡張ユークリッドで求めるので、法と互いに素なら法が素数でなくても正しい。
 *   逆元がないとき (0 で割るなど) の結果は意味のない値になる (エラーにはならない)。
 * コンストラクタ:
 *   ModInt(): 0
 *   ModInt(v): 整数 v (int, long long, unsigned long long, __int128 など。負でもよい) を
 *     mod MOD した値。暗黙に変換されるので mint x = -1; x + 1; 2 * x; x == 0 などと書ける。
 * メソッド:
 *   val(): [0, MOD) の値を int で返す  O(1)
 *   +, -, * と +=, -=, *=: mod MOD での演算  O(1)
 *   /, /=: 逆元を掛ける  O(log MOD)
 *   単項 -, 単項 +  O(1)
 *   ==, !=: 値 (mod MOD) が等しいか。整数とも比べられる (x == 0 など)  O(1)
 *   pow(n): x^n。n は long long。n < 0 のときは inv() の -n 乗  O(log |n|)
 *   inv(): 逆元 x^{-1}  O(log MOD)
 *   get_mod(): 法 MOD を返す (static)
 *   cin >> x: 整数を 1 つ (long long の範囲、負でもよい) 読んで mod を取る
 *   cout << x: val() を出力する
 * 遅延セグ木での使い方の例 (区間アフィン変換・区間和): 要素は pair<mint, mint> (和, 長さ)、
 *   作用素は pair<mint, mint> (x -> b x + c)、単位元はそれぞれ {0, 0} と {1, 0}。
 *   test/modint/sol.cpp に実際のコードがある。
 */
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
