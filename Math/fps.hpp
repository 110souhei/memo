template <typename M>
struct FPS : vector<M> {
    using vector<M>::vector;
    FPS() = default;
    FPS(const vector<M>& v) : vector<M>(v) {}

    int size() const { return vector<M>::size(); }

    static void ntt(vector<M>& a, bool invert) {
        int n = a.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) swap(a[i], a[j]);
        }
        vector<M> ws(n / 2 + 1);
        for (int len = 2; len <= n; len <<= 1) {
            M w = M(3).pow((M::get_mod() - 1) / len);
            if (invert) w = w.inv();
            int half = len >> 1;
            ws[0] = 1;
            for (int i = 1; i < half; i++) ws[i] = ws[i - 1] * w;
            for (int i = 0; i < n; i += len) {
                for (int j = 0; j < half; j++) {
                    M u = a[i + j], v = a[i + j + half] * ws[j];
                    a[i + j] = u + v;
                    a[i + j + half] = u - v;
                }
            }
        }
        if (invert) {
            M ni = M(n).inv();
            for (auto& x : a) x *= ni;
        }
    }

    static FPS convolution(const FPS& a, const FPS& b) {
        if (a.empty() || b.empty()) return {};
        int need = a.size() + b.size() - 1;
        if (min(a.size(), b.size()) <= 32) {
            FPS c(need);
            for (int i = 0; i < a.size(); i++) {
                for (int j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
            }
            return c;
        }
        int n = 1;
        while (n < need) n <<= 1;
        vector<M> x(a.begin(), a.end()), y(b.begin(), b.end());
        x.resize(n), y.resize(n);
        ntt(x, false), ntt(y, false);
        for (int i = 0; i < n; i++) x[i] *= y[i];
        ntt(x, true);
        x.resize(need);
        return x;
    }

    // 先頭 n 項 (足りなければ 0 で埋める)
    FPS pre(int n) const {
        FPS r(this->begin(), this->begin() + min(size(), n));
        r.resize(n);
        return r;
    }

    FPS& operator+=(const FPS& r) {
        if (r.size() > size()) this->resize(r.size());
        for (int i = 0; i < r.size(); i++) (*this)[i] += r[i];
        return *this;
    }
    FPS& operator-=(const FPS& r) {
        if (r.size() > size()) this->resize(r.size());
        for (int i = 0; i < r.size(); i++) (*this)[i] -= r[i];
        return *this;
    }
    FPS& operator*=(const FPS& r) { return *this = convolution(*this, r); }
    FPS& operator*=(const M& v) {
        for (auto& x : *this) x *= v;
        return *this;
    }
    FPS operator-() const {
        FPS r(*this);
        for (auto& x : r) x = -x;
        return r;
    }
    friend FPS operator+(FPS l, const FPS& r) { return l += r; }
    friend FPS operator-(FPS l, const FPS& r) { return l -= r; }
    friend FPS operator*(const FPS& l, const FPS& r) { return convolution(l, r); }
    friend FPS operator*(FPS l, const M& v) { return l *= v; }
    friend FPS operator*(const M& v, FPS r) { return r *= v; }

    FPS diff() const {
        FPS r(max(0, size() - 1));
        for (int i = 1; i < size(); i++) r[i - 1] = (*this)[i] * M(i);
        return r;
    }

    FPS integral() const {
        FPS r(size() + 1);
        for (int i = 0; i < size(); i++) r[i + 1] = (*this)[i] / M(i + 1);
        return r;
    }

    // 1/f mod x^n。f[0] != 0
    FPS inv(int n = -1) const {
        if (n < 0) n = size();
        FPS g{(*this)[0].inv()};
        for (int m = 1; m < n; m <<= 1) {
            FPS h = -(pre(2 * m) * g).pre(2 * m);
            h[0] += M(2);
            g = (g * h).pre(2 * m);
        }
        return g.pre(n);
    }

    // log f mod x^n。f[0] == 1
    FPS log(int n = -1) const {
        if (n < 0) n = size();
        if (n == 0) return {};
        return (diff() * inv(n)).pre(n - 1).integral();
    }

    // exp f mod x^n。f[0] == 0
    FPS exp(int n = -1) const {
        if (n < 0) n = size();
        FPS g{M(1)};
        for (int m = 1; m < n; m <<= 1) {
            FPS h = pre(2 * m) - g.log(2 * m);
            h[0] += M(1);
            g = (g * h).pre(2 * m);
        }
        return g.pre(n);
    }

    // f^k mod x^n。k >= 0
    FPS pow(long long k, int n = -1) const {
        if (n < 0) n = size();
        if (k == 0) {
            FPS r(n);
            if (n > 0) r[0] = 1;
            return r;
        }
        int z = 0;
        while (z < size() && (*this)[z] == M(0)) z++;
        if (z == size() || (__int128)z * k >= n) return FPS(n);
        int len = n - z * k;
        M c = (*this)[z];
        FPS g(this->begin() + z, this->end());
        g *= c.inv();
        g = (g.log(len) * M(k)).exp(len) * c.pow(k);
        FPS r(n);
        for (int i = 0; i < len; i++) r[i + z * k] = g[i];
        return r;
    }

    // 多項式としての商と余り。g の最高次の係数 (g.back()) != 0
    pair<FPS, FPS> divmod(const FPS& g) const {
        if (size() < g.size()) return {FPS(), *this};
        int k = size() - g.size() + 1;
        FPS a(this->rbegin(), this->rend()), b(g.rbegin(), g.rend());
        FPS q = (a.pre(k) * b.inv(k)).pre(k);
        reverse(q.begin(), q.end());
        FPS r = (*this - g * q).pre(g.size() - 1);
        return {q, r};
    }

    M eval(M x) const {
        M res = 0;
        for (int i = size() - 1; i >= 0; i--) res = res * x + (*this)[i];
        return res;
    }

    // [x^N] P(x) / Q(x) (Bostan-Mori)。Q[0] != 0
    static M nth_term(FPS P, FPS Q, long long N) {
        while (N > 0) {
            FPS Qm = Q;
            for (int i = 1; i < Qm.size(); i += 2) Qm[i] = -Qm[i];
            FPS PQ = P * Qm, QQ = Q * Qm;
            P.clear(), Q.clear();
            for (int i = N & 1; i < PQ.size(); i += 2) P.push_back(PQ[i]);
            for (int i = 0; i < QQ.size(); i += 2) Q.push_back(QQ[i]);
            N >>= 1;
        }
        return P.empty() ? M(0) : P[0] / Q[0];
    }
};
