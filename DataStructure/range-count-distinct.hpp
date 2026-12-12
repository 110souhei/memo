// p[i] = (a[i] と同じ値が i より前に最後に現れた位置) + 1、なければ 0
// i が [l, r) でその値の最初の出現 <=> l <= i < r かつ p[i] <= l
template <typename T>
vector<int> distinct_prev_occurrence(const vector<T>& a) {
    int n = a.size();
    vector<pair<T, int>> s(n);
    rep(i, n) s[i] = {a[i], i};
    sort(s.begin(), s.end());
    vector<int> p(n, 0);
    for (int k = 1; k < n; k++) {
        if (!(s[k - 1].first < s[k].first)) p[s[k].second] = s[k - 1].second + 1;
    }
    return p;
}

// オフライン版。qs[j] = (l, r) の区間 [l, r) に現れる値の重みの和 (同じ値は 1 回だけ、重みは区間で最初の出現のもの)
// 右端で並べ、BIT に p[i] の位置で w[i] を足していく。答えは (p[i] <= l の和) - (w[0] + ... + w[l - 1])
template <typename T, typename S>
vector<S> range_distinct_sum(const vector<T>& a, const vector<S>& w, const vector<P>& qs) {
    int n = a.size(), q = qs.size();
    vector<int> p = distinct_prev_occurrence(a), head(n + 1, -1), nxt(q);
    rep(j, q) if (qs[j].first < qs[j].second) nxt[j] = head[qs[j].second], head[qs[j].second] = j;
    vector<S> bit(n + 1, S()), pre(n + 1, S()), res(q, S());
    rep(i, n) {
        pre[i + 1] = pre[i] + w[i];
        for (int k = p[i] + 1; k <= n; k += k & -k) bit[k] += w[i];
        for (int j = head[i + 1]; j != -1; j = nxt[j]) {
            S s = S();
            for (int k = qs[j].first + 1; k > 0; k -= k & -k) s += bit[k];
            res[j] = s - pre[qs[j].first];
        }
    }
    return res;
}

template <typename T>
vector<int> range_count_distinct(const vector<T>& a, const vector<P>& qs) {
    return range_distinct_sum(a, vector<int>(a.size(), 1), qs);
}

// オンライン版。p をウェーブレット行列に載せ、[l, r) で p[i] > l の個数 (重みの和) を引く
// w を渡すと sum も使える (段ごとに重みの累積和を持つので、メモリ N log N 個の S)
template <typename T, typename S = ll>
struct RangeCountDistinct {
    struct Block {
        unsigned long long bit;
        int cnt;
    };
    int n, lg;
    vector<int> zeros;
    vector<vector<Block>> bv;
    vector<vector<S>> ws;  // ws[h]: h 段目で並べ替えた後の重みの累積和。ws[lg] は元の並び

    explicit RangeCountDistinct(const vector<T>& a) : RangeCountDistinct(a, vector<S>()) {}
    RangeCountDistinct(const vector<T>& a, const vector<S>& w) : n(a.size()), lg(0) {
        while ((1 << lg) < n) lg++;
        vector<int> p = distinct_prev_occurrence(a), np(n);
        vector<S> v(w), nv(w.size());
        zeros.assign(lg, 0);
        bv.assign(lg, vector<Block>(n / 64 + 1, Block{0, 0}));
        if (!w.empty()) ws.assign(lg + 1, vector<S>(n + 1, S()));
        auto acc = [&](int h) {
            if (!w.empty()) rep(i, n) ws[h][i + 1] = ws[h][i] + v[i];
        };
        acc(lg);
        for (int h = lg - 1; h >= 0; h--) {
            rep(i, n) zeros[h] += !(p[i] >> h & 1);
            int x = 0, y = zeros[h];
            rep(i, n) {
                bool one = p[i] >> h & 1;
                if (one) bv[h][i >> 6].bit |= 1ULL << (i & 63);
                int j = one ? y++ : x++;
                np[j] = p[i];
                if (!w.empty()) nv[j] = v[i];
            }
            for (int k = 0; k < n / 64; k++) bv[h][k + 1].cnt = bv[h][k].cnt + __builtin_popcountll(bv[h][k].bit);
            swap(p, np), swap(v, nv);
            acc(h);
        }
    }

    // [l, r) に現れる値の種類数。O(log N)
    int count(int l, int r) const {
        if (l >= r) return 0;
        int res = r - l;
        walk(l, r, [&](int, int s, int e) { res -= e - s; });
        return res;
    }

    // [l, r) に現れる値の重みの和 (重みは区間で最初の出現のもの)。w を渡して作ったときだけ。O(log N)
    S sum(int l, int r) const {
        if (l >= r) return S();
        S res = ws[lg][r] - ws[lg][l];
        walk(l, r, [&](int h, int s, int e) { res -= ws[h][e] - ws[h][s]; });
        return res;
    }

private:
    int rank1(int h, int i) const {
        const Block& b = bv[h][i >> 6];
        return b.cnt + __builtin_popcountll(b.bit & ((1ULL << (i & 63)) - 1));
    }

    // 上の段から l のビットをたどり、l のビットが 0 の段で 1 側へ行く部分 (p[i] > l になる) を f(h, s, e) に渡す
    template <typename F>
    void walk(int l, int r, const F& f) const {
        int s = l, e = r;
        for (int h = lg - 1; h >= 0 && s < e; h--) {
            int s1 = rank1(h, s), e1 = rank1(h, e);
            if (l >> h & 1) {
                s = zeros[h] + s1, e = zeros[h] + e1;
            } else {
                f(h, zeros[h] + s1, zeros[h] + e1);
                s -= s1, e -= e1;
            }
        }
    }
};
