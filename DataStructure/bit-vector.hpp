// FILE: DataStructure/bit-vector.hpp
// つまみビットベクタ。ビット位置を set したあと build() を呼び，
// rank/select を O(1)／O(log n) で実行する。

template <typename T = int>
struct BitVector {
    int n;                  // ビット数
    vector<unsigned long long> words;  // 64bit ごとに格納
    vector<T> cnt;          // cnt[w] = 1 の数( words[0..w-1] まで)

    explicit BitVector(int n_) : n(n_), words((n_ + 63) >> 6) {}

    // i を 1 に設定（build 前に呼び出す）
    void set(int i) {
        assert(0 <= i && i < n);
        words[i >> 6] |= 1ULL << (i & 63);
    }

    // ビットを設定後にビルド
    void build() {
        int W = words.size();
        cnt.assign(W + 1, 0);
        for (int w = 0; w < W; ++w) {
            cnt[w + 1] = cnt[w] + __builtin_popcountll(words[w]);
        }
    }

    // i のビット値（0 か 1）
    bool get(int i) const {
        assert(0 <= i && i < n);
        return (int)((words[i >> 6] >> (i & 63)) & 1ULL);
    }

    // [0, r) の 1 の個数
    int rank1(int r) const {
        assert(0 <= r && r <= n);
        int w = r >> 6;
        int bits = r & 63;
        int res = cnt[w];
        if (bits) {
            unsigned long long mask = (1ULL << bits) - 1;
            res += __builtin_popcountll(words[w] & mask);
        }
        return res;
    }

    // [0, r) の 0 の個数
    int rank0(int r) const {
        return r - rank1(r);
    }

    // k (0-indexed) 番目の 1 の位置（存在しなければ -1）
    int select1(int k) const {
        if (k < 0) return -1;
        int W = words.size();
        if (k >= cnt[W]) return -1;           // 1 が足らない
        // largest w with cnt[w] <= k   (so that cnt[w+1] > k)
        int l = 0, r = W;
        while (l < r) {
            int m = (l + r) >> 1;
            if (cnt[m] <= k) l = m + 1;
            else r = m;
        }
        int w = l - 1;
        int offset = k - cnt[w];
        // 0 以外のビット内で offset 番目の 1 を探す
        int bit = 0;
        int rem = offset;
        unsigned long long x = words[w];
        while (true) {
            if (x & 1ULL) {
                if (rem == 0) return w * 64 + bit;
                --rem;
            }
            ++bit;
            x >>= 1;
        }
    }

    // k (0-indexed) 番目の 0 の位置（存在しなければ -1）
    int select0(int k) const {
        if (k < 0) return -1;
        int W = words.size();
        int totalZeros = n - cnt[W];
        if (k >= totalZeros) return -1;       // 0 が足らない
        // largest w with zeros_prefix[w] <= k
        int l = 0, r = W;
        while (l < r) {
            int m = (l + r) >> 1;
            int zeros_before = (m << 6) - cnt[m];
            if (zeros_before <= k) l = m + 1;
            else r = m;
        }
        int w = l - 1;
        int zeros_before = (w << 6) - cnt[w];
        int offset = k - zeros_before;
        int bits_in_word = (w + 1) << 6 <= n ? 64 : n - (w << 6);
        unsigned long long mask = bits_in_word == 64 ? ~0ULL : ((1ULL << bits_in_word) - 1);
        unsigned long long zeros_mask = (~words[w]) & mask;
        // 0 の位置は zeros_mask の 1 ビットに対応
        int bit = 0;
        int rem = offset;
        unsigned long long x = zeros_mask;
        while (true) {
            if (x & 1ULL) {
                if (rem == 0) return w * 64 + bit;
                --rem;
            }
            ++bit;
            x >>= 1;
        }
    }
};
