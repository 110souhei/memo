struct ZobristHash {
    using u64 = unsigned long long;
    mt19937_64 rng;
    map<ll, u64> table;

    // 乱数のシードは実行ごとに変える (ハッシュを狙った撃墜への対策)
    ZobristHash() : rng(chrono::steady_clock::now().time_since_epoch().count()) {}

    // 値 x に割り当てた乱数。初めて見る値なら新しく割り当てる
    u64 operator()(ll x) {
        auto it = table.find(x);
        if (it != table.end()) return it->second;
        return table[x] = rng();
    }

    // h[i] = a[0, i) に出てくる値の集合 (重複は 1 回と数える) のハッシュ。XOR で作る
    vector<u64> prefix_set(const vector<ll>& a) {
        vector<u64> h(a.size() + 1, 0);
        set<ll> seen;
        for (int i = 0; i < (int)a.size(); i++) {
            h[i + 1] = h[i] ^ (seen.insert(a[i]).second ? (*this)(a[i]) : 0);
        }
        return h;
    }

    // h[i] = a[0, i) の多重集合のハッシュ。和 (mod 2^64) で作るので、区間 [l, r) のハッシュは h[r] - h[l]
    vector<u64> prefix_multiset(const vector<ll>& a) {
        vector<u64> h(a.size() + 1, 0);
        for (int i = 0; i < (int)a.size(); i++) h[i + 1] = h[i] + (*this)(a[i]);
        return h;
    }
};
