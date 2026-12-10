template <int B = 60>
struct XorBasis {
    using u64 = unsigned long long;
    array<u64, B> b{};   // b[i]: 最上位ビットが i の基底 (なければ 0)
    int rank = 0;

    // x を足す。基底が増えたら true
    bool insert(u64 x) {
        for (int i = B - 1; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) {
                b[i] = x;
                rank++;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }

    // x が今までの値の xor で作れるか
    bool contains(u64 x) const {
        for (int i = B - 1; i >= 0; i--) {
            if ((x >> i & 1) && b[i]) x ^= b[i];
        }
        return x == 0;
    }

    // 作れる値と x の xor の最大値 (x = 0 なら作れる値の最大値)
    u64 max_xor(u64 x = 0) const {
        for (int i = B - 1; i >= 0; i--) x = max(x, x ^ b[i]);
        return x;
    }

    // 作れる値と x の xor の最小値
    u64 min_xor(u64 x = 0) const {
        for (int i = B - 1; i >= 0; i--) x = min(x, x ^ b[i]);
        return x;
    }

    // 作れる値 (0 を含む、2^rank 個) を小さい順に並べた k 番目 (0-indexed)。k < 2^rank
    u64 kth(u64 k) const {
        vector<u64> red;
        array<u64, B> c = b;
        for (int i = 0; i < B; i++) {
            if (!c[i]) continue;
            for (int j = i + 1; j < B; j++) {
                if (c[j] >> i & 1) c[j] ^= c[i];
            }
        }
        for (int i = 0; i < B; i++) {
            if (c[i]) red.push_back(c[i]);
        }
        u64 res = 0;
        for (int i = 0; i < (int)red.size(); i++) {
            if (k >> i & 1) res ^= red[i];
        }
        return res;
    }

    // 別の基底をまとめる
    void merge(const XorBasis& o) {
        for (int i = 0; i < B; i++) {
            if (o.b[i]) insert(o.b[i]);
        }
    }
};
