// y[i] = f(i) (i = 0, ..., n) から n 次以下の多項式 f の f(x) を求める
template <typename T>
T lagrange_interpolation(const vector<T>& y, ll x) {
    int n = (int)y.size() - 1;
    if (n < 0) return T(0);
    if (0 <= x && x <= n) return y[x];
    // fi[i] = 1 / i!, suf[i] = (x - i)(x - i - 1)...(x - n)
    vector<T> fi(n + 1), suf(n + 2);
    T f = T(1);
    for (int i = 1; i <= n; i++) f = f * T(i);
    fi[n] = T(1) / f;
    for (int i = n; i > 0; i--) fi[i - 1] = fi[i] * T(i);
    suf[n + 1] = T(1);
    for (int i = n; i >= 0; i--) suf[i] = suf[i + 1] * T(x - i);
    T res = T(0), pre = T(1);
    for (int i = 0; i <= n; i++) {
        // y[i] Π_{j≠i} (x - j) / (i! (n - i)! (-1)^(n - i))
        T t = y[i] * pre * suf[i + 1] * fi[i] * fi[n - i];
        res = (n - i) % 2 ? res - t : res + t;
        pre = pre * T(x - i);
    }
    return res;
}

// 相異なる x[i] で f(x[i]) = y[i] となる (n - 1) 次以下の多項式 f の係数 (低次から n 個)
template <typename T>
vector<T> polynomial_interpolation(const vector<T>& x, const vector<T>& y) {
    int n = x.size();
    vector<T> m(n + 1, T(0)), res(n, T(0)), q(n);
    // m = Π (X - x[i])
    m[0] = T(1);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j >= 0; j--) m[j] = (j ? m[j - 1] : T(0)) - x[i] * m[j];
    }
    for (int i = 0; i < n; i++) {
        T w = T(1);
        for (int j = 0; j < n; j++) if (j != i) w = w * (x[i] - x[j]);
        T c = y[i] / w;
        // q = m / (X - x[i])
        q[n - 1] = m[n];
        for (int j = n - 1; j > 0; j--) q[j - 1] = m[j] + x[i] * q[j];
        for (int j = 0; j < n; j++) res[j] = res[j] + c * q[j];
    }
    return res;
}

// Σ_{i=0}^{n-1} i^k (0^0 = 1)。k + 1 次多項式として k + 2 点から補間する
template <typename T>
T sum_of_powers(ll n, int k) {
    auto power = [&](T a) {
        T r = T(1);
        for (int e = k; e; e >>= 1, a = a * a) if (e & 1) r = r * a;
        return r;
    };
    // pw[i] = i^k を線形篩で (素数だけ累乗を計算する)
    vector<T> pw(k + 1, T(0)), y(k + 2);
    vector<int> lp(k + 1, 0), primes;
    pw[0] = k == 0 ? T(1) : T(0);
    if (k >= 1) pw[1] = T(1);
    for (int i = 2; i <= k; i++) {
        if (lp[i] == 0) lp[i] = i, primes.push_back(i), pw[i] = power(T(i));
        for (int p : primes) {
            if (p > lp[i] || (ll)i * p > k) break;
            lp[i * p] = p;
            pw[i * p] = pw[i] * pw[p];
        }
    }
    y[0] = T(0);
    for (int i = 0; i <= k; i++) y[i + 1] = y[i] + pw[i];
    return lagrange_interpolation(y, n);
}
