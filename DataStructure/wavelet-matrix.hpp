template <typename T>
struct WaveletMatrix {
    struct BitVector {
        vector<unsigned long long> b;
        vector<int> s;
        explicit BitVector(int n = 0) : b(n / 64 + 1, 0), s(n / 64 + 2, 0) {}
        void set(int i) { b[i >> 6] |= 1ULL << (i & 63); }
        void build() {
            for (int i = 0; i < (int)b.size(); i++) s[i + 1] = s[i] + __builtin_popcountll(b[i]);
        }
        int rank1(int i) const { return s[i >> 6] + __builtin_popcountll(b[i >> 6] & ((1ULL << (i & 63)) - 1)); }
        int rank0(int i) const { return i - rank1(i); }
    };

    int n, lg;
    vector<T> xs;
    vector<BitVector> bv;
    vector<int> zeros;

    explicit WaveletMatrix(const vector<T>& a) : n(a.size()), lg(1), xs(a) {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        while ((1 << lg) < (int)xs.size()) lg++;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin();
        bv.assign(lg, BitVector(n));
        zeros.assign(lg, 0);
        for (int h = lg - 1; h >= 0; h--) {
            vector<int> l, r;
            for (int i = 0; i < n; i++) {
                if (v[i] >> h & 1) bv[h].set(i), r.push_back(v[i]);
                else l.push_back(v[i]);
            }
            bv[h].build();
            zeros[h] = l.size();
            l.insert(l.end(), r.begin(), r.end());
            v = l;
        }
    }

    // [l, r) の中で k 番目 (0-indexed) に小さい値。k < r - l
    T kth_smallest(int l, int r, int k) const {
        int res = 0;
        for (int h = lg - 1; h >= 0; h--) {
            int l0 = bv[h].rank0(l), r0 = bv[h].rank0(r);
            if (k < r0 - l0) {
                l = l0, r = r0;
            } else {
                k -= r0 - l0, res |= 1 << h;
                l = zeros[h] + (l - l0), r = zeros[h] + (r - r0);
            }
        }
        return xs[res];
    }

    T kth_largest(int l, int r, int k) const { return kth_smallest(l, r, r - l - 1 - k); }

    // [l, r) の中で値が lo 以上 hi 未満の個数
    int range_freq(int l, int r, T lo, T hi) const {
        if (!(lo < hi)) return 0;
        return count_less(l, r, hi) - count_less(l, r, lo);
    }

    // [l, r) の中で x 未満の個数
    int count_less(int l, int r, T x) const {
        int c = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
        if (c >= (int)xs.size()) return r - l;
        int res = 0;
        for (int h = lg - 1; h >= 0; h--) {
            int l0 = bv[h].rank0(l), r0 = bv[h].rank0(r);
            if (c >> h & 1) {
                res += r0 - l0;
                l = zeros[h] + (l - l0), r = zeros[h] + (r - r0);
            } else {
                l = l0, r = r0;
            }
        }
        return res;
    }

    // [l, r) の中で x 未満の最大値
    optional<T> prev_value(int l, int r, T x) const {
        int c = count_less(l, r, x);
        if (c == 0) return nullopt;
        return kth_smallest(l, r, c - 1);
    }

    // [l, r) の中で x 以上の最小値
    optional<T> next_value(int l, int r, T x) const {
        int c = count_less(l, r, x);
        if (c == r - l) return nullopt;
        return kth_smallest(l, r, c);
    }
};
