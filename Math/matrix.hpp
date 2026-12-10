template <typename T>
struct Matrix {
    vector<vector<T>> a;

    Matrix() = default;

    Matrix(int h, int w, const T& v = T()) : a(h, vector<T>(w, v)) {}

    explicit Matrix(const vector<vector<T>>& v) : a(v) {}

    static Matrix identity(int n) {
        Matrix m(n, n);
        for (int i = 0; i < n; i++) m.a[i][i] = T(1);
        return m;
    }

    int height() const { return a.size(); }
    int width() const { return a.empty() ? 0 : a[0].size(); }

    vector<T>& operator[](int i) { return a[i]; }
    const vector<T>& operator[](int i) const { return a[i]; }

    Matrix& operator+=(const Matrix& b) {
        for (int i = 0; i < height(); i++) {
            for (int j = 0; j < width(); j++) a[i][j] += b.a[i][j];
        }
        return *this;
    }

    Matrix& operator-=(const Matrix& b) {
        for (int i = 0; i < height(); i++) {
            for (int j = 0; j < width(); j++) a[i][j] -= b.a[i][j];
        }
        return *this;
    }

    Matrix& operator*=(const Matrix& b) { return *this = *this * b; }

    friend Matrix operator+(Matrix l, const Matrix& r) { return l += r; }
    friend Matrix operator-(Matrix l, const Matrix& r) { return l -= r; }

    // (h x m) * (m x w)
    friend Matrix operator*(const Matrix& l, const Matrix& r) {
        int h = l.height(), m = l.width(), w = r.width();
        Matrix c(h, w);
        for (int i = 0; i < h; i++) {
            for (int k = 0; k < m; k++) {
                const T& x = l.a[i][k];
                for (int j = 0; j < w; j++) c.a[i][j] += x * r.a[k][j];
            }
        }
        return c;
    }

    // 行列 (h x m) と列ベクトル (長さ m) の積
    friend vector<T> operator*(const Matrix& l, const vector<T>& v) {
        vector<T> res(l.height(), T());
        for (int i = 0; i < l.height(); i++) {
            for (int k = 0; k < l.width(); k++) res[i] += l.a[i][k] * v[k];
        }
        return res;
    }

    // 正方行列の e 乗 (e >= 0)
    Matrix pow(long long e) const {
        Matrix res = identity(height()), b = *this;
        for (; e > 0; e >>= 1) {
            if (e & 1) res *= b;
            b *= b;
        }
        return res;
    }

    bool operator==(const Matrix& b) const { return a == b.a; }
    bool operator!=(const Matrix& b) const { return a != b.a; }
};
