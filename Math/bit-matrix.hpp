struct BitMatrix {
    using u64 = unsigned long long;
    int h, w, m;  // m は 1 行の語数。列 w 以降の余ったビットは常に 0
    vector<u64> a;

    explicit BitMatrix(int h = 0, int w = 0) : h(h), w(w), m((w + 63) / 64), a((size_t)h * m) {}

    static BitMatrix identity(int n) {
        BitMatrix e(n, n);
        for (int i = 0; i < n; i++) e.set(i, i, 1);
        return e;
    }

    int height() const { return h; }
    int width() const { return w; }
    bool empty() const { return h == 0; }

    u64* row(int i) { return a.data() + (size_t)i * m; }
    const u64* row(int i) const { return a.data() + (size_t)i * m; }

    int get(int i, int j) const { return row(i)[j >> 6] >> (j & 63) & 1; }
    void flip(int i, int j) { row(i)[j >> 6] ^= 1ULL << (j & 63); }
    void set(int i, int j, bool x) {
        if (get(i, j) != x) flip(i, j);
    }

    // 行 i と長さ w の 01 文字列の変換
    void set_row(int i, const string& s) {
        for (int j = 0; j < w; j++) set(i, j, s[j] == '1');
    }
    string get_row(int i) const {
        string s(w, '0');
        for (int j = 0; j < w; j++) s[j] += get(i, j);
        return s;
    }

    BitMatrix& operator+=(const BitMatrix& b) {
        for (size_t i = 0; i < a.size(); i++) a[i] ^= b.a[i];
        return *this;
    }
    BitMatrix& operator*=(const BitMatrix& b) { return *this = *this * b; }
    friend BitMatrix operator+(BitMatrix l, const BitMatrix& r) { return l += r; }

    // (h x k) * (k x w)
    friend BitMatrix operator*(const BitMatrix& l, const BitMatrix& r) {
        BitMatrix c(l.h, r.w);
        int m = r.m;
        auto add = [m](u64* x, const u64* y) {
            for (int j = 0; j < m; j++) x[j] ^= y[j];
        };
        if (l.h < 64) {  // 行が少ないときは表を作るほうが高くつく
            for (int i = 0; i < l.h; i++) {
                for (int k = 0; k < l.w; k++) {
                    if (l.get(i, k)) add(c.row(i), r.row(k));
                }
            }
            return c;
        }
        // r の 8 行ずつについて、256 通りの和の表を作って引く
        vector<u64> t((size_t)256 * m);
        for (int k = 0; k < l.w; k += 8) {
            int s = 1 << min(8, l.w - k);
            for (int b = 1; b < s; b++) {
                u64* x = t.data() + (size_t)b * m;
                copy_n(t.data() + (size_t)(b & (b - 1)) * m, m, x);
                add(x, r.row(k + __builtin_ctz(b)));
            }
            for (int i = 0; i < l.h; i++) {
                int b = l.row(i)[k >> 6] >> (k & 63) & 255;
                if (b) add(c.row(i), t.data() + (size_t)b * m);
            }
        }
        return c;
    }

    // 行列 (h x w) と列ベクトル (長さ w) の積
    friend vector<int> operator*(const BitMatrix& l, const vector<int>& v) {
        BitMatrix x(1, l.w);
        for (int j = 0; j < l.w; j++) x.set(0, j, v[j]);
        vector<int> res(l.h);
        for (int i = 0; i < l.h; i++) {
            u64 s = 0;
            for (int j = 0; j < l.m; j++) s ^= l.row(i)[j] & x.a[j];
            res[i] = __builtin_parityll(s);
        }
        return res;
    }

    // 正方行列の e 乗 (e >= 0)
    BitMatrix pow(long long e) const {
        BitMatrix res = identity(h), b = *this;
        for (; e > 0; e >>= 1) {
            if (e & 1) res *= b;
            if (e > 1) b *= b;
        }
        return res;
    }

    // 先頭 c_end 列を掃き出し、ピボットの列番号の列を返す (長さ = ランク)
    // full なら行簡約階段形、そうでなければ階段形 (ピボットの下だけ消す)
    vector<int> sweep(int c_end, bool full) {
        vector<int> piv;
        for (int c = 0, r = 0; c < c_end && r < h; c++) {
            int q = c >> 6, p = r;
            while (p < h && !get(p, c)) p++;
            if (p == h) continue;
            // ピボット行の列 c より左は 0 なので、語 q から先だけ触ればよい
            u64* y = row(r);
            if (p != r) swap_ranges(y + q, y + m, row(p) + q);
            for (int i = full ? 0 : p + 1; i < h; i++) {
                if (i == r || !get(i, c)) continue;
                u64* x = row(i);
                for (int j = q; j < m; j++) x[j] ^= y[j];
            }
            piv.push_back(c);
            r++;
        }
        return piv;
    }

    int rank() const {
        BitMatrix b = *this;
        return b.sweep(w, false).size();
    }

    int determinant() const { return rank() == h; }

    // 逆行列。正則でなければ空
    BitMatrix inverse() const {
        BitMatrix b(h, 64 * m + h);  // 右半分が語の境目から始まるように並べる
        for (int i = 0; i < h; i++) {
            copy_n(row(i), m, b.row(i));
            b.set(i, 64 * m + i, 1);
        }
        if ((int)b.sweep(w, true).size() < h) return BitMatrix();
        BitMatrix res(h, h);
        for (int i = 0; i < h; i++) copy_n(b.row(i) + m, m, res.row(i));
        return res;
    }

    // A x = b (A = *this)。解がなければ空
    // あれば行 0 が解の 1 つ、残りの行が A v = 0 の解空間の基底 (w - ランク 本)
    BitMatrix linear_equation(const vector<int>& b) const {
        BitMatrix t(h, w + 1);
        for (int i = 0; i < h; i++) {
            copy_n(row(i), m, t.row(i));
            t.set(i, w, b[i]);
        }
        vector<int> piv = t.sweep(w, true);
        int r = piv.size();
        for (int i = r; i < h; i++) {
            if (t.get(i, w)) return BitMatrix();
        }
        BitMatrix res(w - r + 1, w);
        for (int i = 0; i < r; i++) res.set(0, piv[i], t.get(i, w));
        for (int f = 0, i = 0; f < w; f++) {
            if (i < r && piv[i] == f) {
                i++;
                continue;
            }
            int k = f - i + 1;
            res.set(k, f, 1);
            // 列 f が 0 でないのは、f より左にピボットを持つ行だけ
            for (int j = 0; j < i; j++) res.set(k, piv[j], t.get(j, f));
        }
        return res;
    }

    bool operator==(const BitMatrix& b) const { return h == b.h && w == b.w && a == b.a; }
    bool operator!=(const BitMatrix& b) const { return !(*this == b); }
};
