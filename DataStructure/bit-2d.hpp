// 2 次元 BIT (座標圧縮つき、オフライン)。加算する点を先に add_point で登録し、build してから使う
template <typename C, typename T>
struct BIT2D {
    vector<C> xs;
    vector<pair<C, C>> pts;
    vector<vector<C>> ys;
    vector<vector<T>> dat;

    void add_point(C x, C y) { pts.emplace_back(x, y); }

    void build() {
        for (auto& [x, y] : pts) xs.push_back(x);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int n = xs.size();
        ys.assign(n + 1, {});
        for (auto& [x, y] : pts) {
            for (int i = xid(x) + 1; i <= n; i += i & -i) ys[i].push_back(y);
        }
        dat.resize(n + 1);
        for (int i = 1; i <= n; i++) {
            sort(ys[i].begin(), ys[i].end());
            ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end());
            dat[i].assign(ys[i].size() + 1, T(0));
        }
    }

    // 点 (x, y) に w を足す。(x, y) は登録済みであること
    void add(C x, C y, T w) {
        for (int i = xid(x) + 1; i < (int)ys.size(); i += i & -i) {
            int j = lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin();
            for (j++; j < (int)dat[i].size(); j += j & -j) dat[i][j] += w;
        }
    }

    // xl <= x < xr, yl <= y < yr の点の値の和
    T sum(C xl, C xr, C yl, C yr) const {
        if (xl >= xr || yl >= yr) return T(0);
        return prefix(xr, yl, yr) - prefix(xl, yl, yr);
    }

private:
    int xid(C x) const { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    // x < xr, yl <= y < yr
    T prefix(C xr, C yl, C yr) const {
        T s = T(0);
        for (int i = xid(xr); i > 0; i -= i & -i) {
            s += inner(i, lower_bound(ys[i].begin(), ys[i].end(), yr) - ys[i].begin());
            s -= inner(i, lower_bound(ys[i].begin(), ys[i].end(), yl) - ys[i].begin());
        }
        return s;
    }
    T inner(int i, int j) const {
        T s = T(0);
        for (; j > 0; j -= j & -j) s += dat[i][j];
        return s;
    }
};
