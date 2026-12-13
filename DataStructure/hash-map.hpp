// 単純ハッシュマップ (splitmix64, 線形探査, tombstone, 2^k 容量)
template <class V>
struct HashMap {
    static constexpr unsigned long long SM64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x ^= x >> 30;
        x *= 0xbf58476d1ce4e5b9ULL;
        x ^= x >> 27;
        x *= 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    int cap;               // 容量 (常に 2^k)
    int mask;              // cap-1
    int sz;                // 要素数
    int tomb;              // 削除済み (tombstone) の数

    std::vector<unsigned long long> key; // キー
    std::vector<V> val;                 // 値
    std::vector<char> flag;             // 0: 空, 1: あり, 2: 削除済み

    uint64_t seed;           // splitmix64 用シード

    explicit HashMap(int init_cap = 8) {
        init_cap = std::max(8, init_cap);
        if ((init_cap & (init_cap - 1)) != 0) {
            int p = 1;
            while (p < init_cap) p <<= 1;
            init_cap = p;
        }
        cap = init_cap;
        mask = cap - 1;
        sz = tomb = 0;
        key.assign(cap, 0);
        val.resize(cap);
        flag.assign(cap, 0);
        seed = SM64(std::chrono::steady_clock::now().time_since_epoch().count());
    }

private:
    // 新容量へ再ハッシュ
    void rehash(int new_cap) {
        new_cap = std::max(8, new_cap);
        if ((new_cap & (new_cap - 1)) != 0) {
            int p = 1;
            while (p < new_cap) p <<= 1;
            new_cap = p;
        }
        std::vector<unsigned long long> nk(new_cap);
        std::vector<V> nv(new_cap);
        std::vector<char> nf(new_cap, 0);
        int nmask = new_cap - 1;
        for (int i = 0; i < cap; ++i) {
            if (flag[i] == 1) {
                unsigned long long h = SM64(key[i] + seed);
                int idx = h & nmask;
                while (nf[idx]) idx = (idx + 1) & nmask;
                nk[idx] = key[i];
                nv[idx] = std::move(val[i]);
                nf[idx] = 1;
            }
        }
        cap = new_cap;
        mask = nmask;
        key.swap(nk);
        val.swap(nv);
        flag.swap(nf);
        tomb = 0;
    }

    // キーを探し、見つけたら idx を返す。未発見なら -1 を返す。
    int find_idx(unsigned long long k) const {
        unsigned long long h = SM64(k + seed);
        int idx = h & mask;
        while (flag[idx]) {
            if (flag[idx] == 1 && key[idx] == k) return idx;
            idx = (idx + 1) & mask;
        }
        return -1;
    }

    // 位置を探し、見つけたら idx を返す。未発見なら空き位置 idx を返す。
    int find_place(unsigned long long k, int &first_tomb) const {
        unsigned long long h = SM64(k + seed);
        int idx = h & mask;
        first_tomb = -1;
        while (flag[idx]) {
            if (flag[idx] == 1 && key[idx] == k) return idx;
            else if (flag[idx] == 2 && first_tomb == -1) first_tomb = idx;
            idx = (idx + 1) & mask;
        }
        return first_tomb != -1 ? first_tomb : idx;
    }

    // 再ハッシュ判定
    void maybe_rehash() {
        if (sz + tomb > cap / 2) rehash(cap << 1);
    }

public:
    // 既存か、なければ V() を挿入して参照を返す
    V& operator[](unsigned long long k) {
        int first_tomb;
        int idx = find_place(k, first_tomb);
        if (flag[idx] == 1 && key[idx] == k) {
            return val[idx];
        }
        // 挿入
        flag[idx] = 1;
        key[idx] = k;
        val[idx] = V();
        sz++;
        maybe_rehash();
        // If rehash occurred, the key might have moved; find the new idx
        idx = find_idx(k);
        return val[idx];
    }

    // キーが存在するか
    bool contains(unsigned long long k) const {
        return find_idx(k) != -1;
    }

    // キーを削除。存在していれば true。
    bool erase(unsigned long long k) {
        int idx = find_idx(k);
        if (idx == -1) return false;
        flag[idx] = 2;
        tomb++;
        sz--;
        maybe_rehash();
        return true;
    }

    int size() const { return sz; }
};
