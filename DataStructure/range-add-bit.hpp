// 区間加算・区間和の BIT。添字は 0 始まり、区間は半開区間 [l, r)
template <typename T>
struct RangeAddBIT {
    int n;
    vector<T> b0, b1;   // 前から i 個の和 = prefix(b0, i) + prefix(b1, i) * i

    explicit RangeAddBIT(int n) : n(n), b0(n + 1, T(0)), b1(n + 1, T(0)) {}
    explicit RangeAddBIT(const vector<T>& v) : RangeAddBIT((int)v.size()) {
        for (int i = 1; i <= n; i++) {
            b0[i] += v[i - 1];
            int j = i + (i & -i);
            if (j <= n) b0[j] += b0[i];
        }
    }

    // [l, r) に x を足す
    void add(int l, int r, T x) {
        add_(b0, l, -x * T(l)), add_(b0, r, x * T(r));
        add_(b1, l, x), add_(b1, r, -x);
    }
    void add(int i, T x) { add(i, i + 1, x); }

    // [0, r) の和
    T sum(int r) const { return prefix(b0, r) + prefix(b1, r) * T(r); }
    // [l, r) の和
    T sum(int l, int r) const { return sum(r) - sum(l); }
    T get(int i) const { return sum(i, i + 1); }

private:
    void add_(vector<T>& b, int i, T x) {
        for (i++; i <= n; i += i & -i) b[i] += x;
    }
    T prefix(const vector<T>& b, int r) const {
        T s = T(0);
        for (; r > 0; r -= r & -r) s += b[r];
        return s;
    }
};
