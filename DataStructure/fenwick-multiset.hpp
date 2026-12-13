// 整数 [0, n) での多重集合を Fenwick 木で管理
struct FenwickMultiset {
    int n_;
    vector<long long> bit;
    long long total;

    FenwickMultiset(int n) : n_(n), bit(n + 1, 0), total(0) {}

    // 1 つの位置 idx (0-index) に delta を加える
    inline void add(int idx, long long delta) {
        if (idx < 0 || idx >= n_) return;
        for (++idx; idx <= n_; idx += idx & -idx) bit[idx] += delta;
    }

    // 前から idx (0-index) までの総和 (idx が -1 のとき 0)
    inline long long prefix_sum(int idx) const {
        long long res = 0;
        for (++idx; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
    }

    // 1 つの要素を挿入
    void insert(int x, long long c = 1) {
        if (c <= 0) return;
        add(x, c);
        total += c;
    }

    // 1 つのコピーを削除（存在なら true）
    bool erase(int x) {
        long long cnt = count(x);
        if (cnt > 0) {
            add(x, -1);
            --total;
            return true;
        }
        return false;
    }

    // 要素 x の個数
    long long count(int x) const {
        if (x < 0 || x >= n_) return 0;
        return prefix_sum(x) - prefix_sum(x - 1);
    }

    // 要素 x より小さい総数 (rank)
    long long rank(int x) const {
        if (x <= 0) return 0;
        if (x > n_) return total;
        return prefix_sum(x - 1);
    }

    // 0-indexed k 番目の要素（-1 で範囲外）
    int kth(long long k) const {
        if (k < 0 || k >= total) return -1;
        int pos = 0;
        // max power of two <= n_
        int pw = 1;
        while ((pw << 1) <= n_) pw <<= 1;
        long long cur = 0;
        for (int step = pw; step > 0; step >>= 1) {
            int next = pos + step;
            if (next <= n_ && bit[next] <= k) {
                k -= bit[next];
                pos = next;
            }
        }
        return pos;   // pos is 0-indexed element index
    }

    // 全体のサイズ
    long long size() const { return total; }
};
