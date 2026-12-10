template <typename T>
struct CumulativeSum2D {
    int h = 0, w = 0;
    vector<vector<T>> s;  // s[i][j] = [0, i) x [0, j) の和

    CumulativeSum2D() = default;

    CumulativeSum2D(int h, int w) : h(h), w(w), s(h + 1, vector<T>(w + 1, T())) {}

    explicit CumulativeSum2D(const vector<vector<T>>& a)
        : CumulativeSum2D(a.size(), a.empty() ? 0 : a[0].size()) {
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) s[i + 1][j + 1] = a[i][j];
        }
        build();
    }

    // build の前に、マス (i, j) に x を足す
    void add(int i, int j, const T& x) { s[i + 1][j + 1] += x; }

    void build() {
        for (int i = 1; i <= h; i++) {
            for (int j = 1; j <= w; j++) s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
        }
    }

    // [i1, i2) x [j1, j2) の和
    T sum(int i1, int j1, int i2, int j2) const {
        return s[i2][j2] - s[i1][j2] - s[i2][j1] + s[i1][j1];
    }
};

template <typename T>
struct Imos2D {
    int h = 0, w = 0;
    vector<vector<T>> d;

    Imos2D() = default;

    Imos2D(int h, int w) : h(h), w(w), d(h + 1, vector<T>(w + 1, T())) {}

    // [i1, i2) x [j1, j2) の全マスに x を足す
    void add(int i1, int j1, int i2, int j2, const T& x) {
        d[i1][j1] += x;
        d[i1][j2] -= x;
        d[i2][j1] -= x;
        d[i2][j2] += x;
    }

    // これまでの add をすべて反映した h x w の配列を返す
    vector<vector<T>> build() const {
        vector<vector<T>> t = d;
        for (int i = 0; i <= h; i++) {
            for (int j = 1; j <= w; j++) t[i][j] += t[i][j - 1];
        }
        for (int i = 1; i <= h; i++) {
            for (int j = 0; j <= w; j++) t[i][j] += t[i - 1][j];
        }
        vector<vector<T>> a(h, vector<T>(w));
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) a[i][j] = t[i][j];
        }
        return a;
    }
};
