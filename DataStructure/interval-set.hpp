struct IntervalSet {
    map<long long, long long> mp;   // l -> r で [l, r)。重ならず、隣り合うものはつなげておく
    long long total = 0;            // 含まれる整数の個数

    // [l, r) を足す。新しく増えた個数を返す
    long long insert(long long l, long long r) {
        if (l >= r) return 0;
        auto it = mp.upper_bound(l);
        if (it != mp.begin() && prev(it)->second >= l) it = prev(it);
        long long nl = l, nr = r, covered = 0;
        while (it != mp.end() && it->first <= r) {
            nl = min(nl, it->first), nr = max(nr, it->second);
            covered += max(0LL, min(r, it->second) - max(l, it->first));
            it = mp.erase(it);
        }
        mp[nl] = nr;
        total += (r - l) - covered;
        return (r - l) - covered;
    }

    // [l, r) を取り除く。減った個数を返す
    long long erase(long long l, long long r) {
        if (l >= r) return 0;
        auto it = mp.upper_bound(l);
        if (it != mp.begin() && prev(it)->second > l) it = prev(it);
        long long removed = 0;
        vector<pair<long long, long long>> rest;
        while (it != mp.end() && it->first < r) {
            long long a = it->first, b = it->second;
            removed += min(r, b) - max(l, a);
            if (a < l) rest.push_back({a, l});
            if (r < b) rest.push_back({r, b});
            it = mp.erase(it);
        }
        for (auto [a, b] : rest) mp[a] = b;
        total -= removed;
        return removed;
    }

    // x を含む区間 [l, r)
    optional<pair<long long, long long>> get(long long x) const {
        auto it = mp.upper_bound(x);
        if (it == mp.begin() || prev(it)->second <= x) return nullopt;
        return *prev(it);
    }

    bool contains(long long x) const { return get(x).has_value(); }

    // x 以上で含まれていない最小の整数
    long long mex(long long x = 0) const {
        auto r = get(x);
        return r ? r->second : x;
    }
};
