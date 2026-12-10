template <typename T>
struct LiChaoTree {
    struct Line {
        T a, b;
        T get(T x) const { return a * x + b; }
    };

    int n;
    vector<T> xs;
    vector<Line> seg;
    vector<bool> has;

    explicit LiChaoTree(vector<T> x) : xs(x) {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        if (xs.empty()) xs.push_back(T(0));
        n = 1;
        while (n < (int)xs.size()) n <<= 1;
        xs.resize(n, xs.back());
        seg.assign(2 * n, Line{T(0), T(0)});
        has.assign(2 * n, false);
    }

    // y = a x + b を全体に足す
    void add_line(T a, T b) { insert(1, 0, n, Line{a, b}); }

    // y = a x + b を l <= x < r の範囲だけに足す
    void add_segment(T a, T b, T l, T r) {
        int lo = lower_bound(xs.begin(), xs.end(), l) - xs.begin();
        int hi = lower_bound(xs.begin(), xs.end(), r) - xs.begin();
        Line ln{a, b};
        for (int L = lo + n, R = hi + n, nl = lo, nr = hi, w = 1; L < R; L >>= 1, R >>= 1, w <<= 1) {
            if (L & 1) insert(L, nl, nl + w, ln), L++, nl += w;
            if (R & 1) --R, nr -= w, insert(R, nr, nr + w, ln);
        }
    }

    // x での最小値 (x は最初に渡した座標のどれか)。直線がなければ numeric_limits<T>::max()
    T query(T x) const {
        int k = lower_bound(xs.begin(), xs.end(), x) - xs.begin() + n;
        T res = numeric_limits<T>::max();
        for (; k > 0; k >>= 1) {
            if (has[k]) res = min(res, seg[k].get(x));
        }
        return res;
    }

private:
    void insert(int k, int nl, int nr, Line ln) {
        while (true) {
            if (!has[k]) {
                seg[k] = ln, has[k] = true;
                return;
            }
            int m = (nl + nr) / 2;
            bool lef = ln.get(xs[nl]) < seg[k].get(xs[nl]);
            bool mid = ln.get(xs[m]) < seg[k].get(xs[m]);
            if (mid) swap(seg[k], ln);
            if (nr - nl == 1) return;
            if (lef != mid) k = 2 * k, nr = m;
            else k = 2 * k + 1, nl = m;
        }
    }
};
