template <typename M>
struct Binomial {
    vector<M> f, fi;

    explicit Binomial(int n = 0) { extend(n); }

    void extend(int n) {
        int old = f.size();
        if (n < old) return;
        n = max(n, 2 * old);
        f.resize(n + 1), fi.resize(n + 1);
        f[0] = 1;
        for (int i = max(1, old); i <= n; i++) f[i] = f[i - 1] * M(i);
        fi[n] = f[n].inv();
        for (int i = n; i > 0; i--) fi[i - 1] = fi[i] * M(i);
    }

    M fact(int n) {
        extend(n);
        return f[n];
    }

    M inv_fact(int n) {
        extend(n);
        return fi[n];
    }

    // 1 / n (n >= 1)
    M inv(int n) {
        extend(n);
        return fi[n] * f[n - 1];
    }

    M C(int n, int k) {
        if (n < 0 || k < 0 || k > n) return 0;
        extend(n);
        return f[n] * fi[k] * fi[n - k];
    }

    M P(int n, int k) {
        if (n < 0 || k < 0 || k > n) return 0;
        extend(n);
        return f[n] * fi[n - k];
    }

    // n 種類から重複を許して k 個選ぶ
    M H(int n, int k) {
        if (n == 0 && k == 0) return 1;
        if (n <= 0 || k < 0) return 0;
        return C(n + k - 1, k);
    }

    M catalan(int n) {
        if (n < 0) return 0;
        return C(2 * n, n) * inv(n + 1);
    }
};
