template <int B = 30>
struct BinaryTrie {
    using u64 = unsigned long long;
    struct Node {
        int ch[2] = {-1, -1};
        long long cnt = 0;
    };
    vector<Node> nodes;

    BinaryTrie() : nodes(1) {}

    long long size() const { return nodes[0].cnt; }

    // x を k 個足す (k < 0 なら消す。そのとき x は -k 個以上入っていること)
    void insert(u64 x, long long k = 1) {
        int v = 0;
        nodes[v].cnt += k;
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1;
            if (nodes[v].ch[b] < 0) {
                nodes[v].ch[b] = nodes.size();
                nodes.emplace_back();
            }
            v = nodes[v].ch[b];
            nodes[v].cnt += k;
        }
    }

    void erase(u64 x, long long k = 1) { insert(x, -k); }

    long long count(u64 x) const {
        int v = 0;
        for (int i = B - 1; i >= 0 && v >= 0; i--) v = nodes[v].ch[x >> i & 1];
        return v < 0 ? 0 : nodes[v].cnt;
    }

    // min (y xor x)。空でないこと
    u64 min_xor(u64 x) const {
        int v = 0;
        u64 res = 0;
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1;
            int c = nodes[v].ch[b];
            if (c >= 0 && nodes[c].cnt > 0) v = c;
            else v = nodes[v].ch[b ^ 1], res |= 1ULL << i;
        }
        return res;
    }

    u64 max_xor(u64 x) const { return min_xor(x ^ ((B == 64 ? 0ULL : (1ULL << B)) - 1)) ^ ((B == 64 ? 0ULL : (1ULL << B)) - 1); }

    // (y xor mask) を小さい順に並べた k 番目 (0-indexed) の値。k < size()
    u64 kth(long long k, u64 mask = 0) const {
        int v = 0;
        u64 res = 0;
        for (int i = B - 1; i >= 0; i--) {
            int b = mask >> i & 1;
            int c = nodes[v].ch[b];
            long long cnt = c >= 0 ? nodes[c].cnt : 0;
            if (k < cnt) v = c;
            else k -= cnt, v = nodes[v].ch[b ^ 1], res |= 1ULL << i;
        }
        return res;
    }

    // (y xor mask) < x となる要素 y の個数
    long long count_less(u64 x, u64 mask = 0) const {
        int v = 0;
        long long res = 0;
        for (int i = B - 1; i >= 0 && v >= 0; i--) {
            int b = mask >> i & 1;
            if (x >> i & 1) {
                int c = nodes[v].ch[b];
                if (c >= 0) res += nodes[c].cnt;
                v = nodes[v].ch[b ^ 1];
            } else {
                v = nodes[v].ch[b];
            }
        }
        return res;
    }
};
