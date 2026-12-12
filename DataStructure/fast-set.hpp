struct FastSet {
    using u64 = unsigned long long;
    int n, cnt = 0;
    vector<vector<u64>> seg;   // seg[h + 1] の i ビット目 = seg[h][i] が 0 でない

    explicit FastSet(int n = 0) : n(n) {
        int m = n;
        do {
            m = m / 64 + (m % 64 != 0);
            seg.push_back(vector<u64>(m));
        } while (m > 1);
    }

    // s[i] == '1' である i を入れた集合。O(N)
    explicit FastSet(const string& s) : FastSet((int)s.size()) {
        for (int i = 0; i < n; i++) seg[0][i >> 6] |= u64(s[i] == '1') << (i & 63);
        for (u64 x : seg[0]) cnt += __builtin_popcountll(x);
        for (int h = 0; h + 1 < (int)seg.size(); h++) {
            for (int i = 0; i < (int)seg[h].size(); i++) seg[h + 1][i >> 6] |= u64(seg[h][i] != 0) << (i & 63);
        }
    }

    int size() const { return cnt; }
    bool empty() const { return cnt == 0; }

    bool contains(int i) const { return 0 <= i && i < n && (seg[0][i >> 6] >> (i & 63) & 1); }

    // 新しく入ったら true
    bool insert(int i) {
        if (contains(i)) return false;
        cnt++;
        for (auto& v : seg) {
            u64 old = v[i >> 6];
            v[i >> 6] |= 1ULL << (i & 63);
            if (old) break;
            i >>= 6;
        }
        return true;
    }

    // 入っていて消えたら true
    bool erase(int i) {
        if (!contains(i)) return false;
        cnt--;
        for (auto& v : seg) {
            v[i >> 6] &= ~(1ULL << (i & 63));
            if (v[i >> 6]) break;
            i >>= 6;
        }
        return true;
    }

    // i 以上の最小の要素。なければ n
    int next(int i) const {
        if (i < 0) i = 0;
        if (i >= n) return n;
        for (int h = 0; h < (int)seg.size(); h++) {
            if ((i >> 6) >= (int)seg[h].size()) break;
            u64 x = seg[h][i >> 6] >> (i & 63);
            if (x) {
                i += __builtin_ctzll(x);
                while (h > 0) i = i << 6 | __builtin_ctzll(seg[--h][i]);
                return i;
            }
            i = (i >> 6) + 1;
        }
        return n;
    }

    // i 以下の最大の要素。なければ -1
    int prev(int i) const {
        if (i >= n) i = n - 1;
        for (int h = 0; h < (int)seg.size() && i >= 0; h++) {
            u64 x = seg[h][i >> 6] << (63 - (i & 63));
            if (x) {
                i -= __builtin_clzll(x);
                while (h > 0) i = i << 6 | (63 - __builtin_clzll(seg[--h][i]));
                return i;
            }
            i = (i >> 6) - 1;
        }
        return -1;
    }

    int min() const { return next(0); }
    int max() const { return prev(n - 1); }

    // [l, r) の要素 i について小さい順に f(i) を呼ぶ。f の中で i を消してもよい
    template <typename F>
    void enumerate(int l, int r, F f) const {
        if (r > n) r = n;
        for (int i = next(l); i < r; i = next(i + 1)) f(i);
    }
};
