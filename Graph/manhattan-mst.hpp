// マンハッタン距離の最小全域木の候補の辺 {重み, u, v}。高々 4N 本で、この中に最小全域木がある。O(N log N)
vector<tuple<ll, int, int>> manhattan_mst_candidates(const vector<pair<ll, ll>>& p) {
    int n = p.size();
    vector<ll> xs(n), ys(n);
    rep(i, n) xs[i] = p[i].first, ys[i] = p[i].second;
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    vector<tuple<ll, int, int>> res;
    // 座標を (x, y), (y, x), (-x, y), (y, -x) と変えて 4 回 (辺は無向なので 8 方向を覆う)。
    // 各回で、点 j から見て x - x_j >= y - y_j >= 0 の扇形にある最も近い点 i を求める
    rep(s, 2) {
        rep(t, 2) {
            sort(ord.begin(), ord.end(), [&](int a, int b) { return xs[a] + ys[a] < xs[b] + ys[b]; });
            map<ll, int> mp;   // キー -y: まだ相手の見つかっていない点
            for (int i : ord) {
                for (auto it = mp.lower_bound(-ys[i]); it != mp.end(); it = mp.erase(it)) {
                    int j = it->second;
                    if (xs[i] - xs[j] < ys[i] - ys[j]) break;
                    res.emplace_back(abs(xs[i] - xs[j]) + abs(ys[i] - ys[j]), i, j);
                }
                mp[-ys[i]] = i;
            }
            swap(xs, ys);
        }
        for (auto& x : xs) x = -x;
    }
    return res;
}

// マンハッタン距離の最小全域木 {重みの合計, 辺 {重み, u, v} の列 (N - 1 本、重みの昇順)}。O(N log N)
pair<ll, vector<tuple<ll, int, int>>> manhattan_mst(const vector<pair<ll, ll>>& p) {
    int n = p.size();
    auto es = manhattan_mst_candidates(p);
    sort(es.begin(), es.end());
    vector<int> par(n, -1);
    auto find = [&](int x) {
        int r = x;
        while (par[r] >= 0) r = par[r];
        while (par[x] >= 0) {
            int nx = par[x];
            par[x] = r;
            x = nx;
        }
        return r;
    };
    ll cost = 0;
    vector<tuple<ll, int, int>> used;
    for (auto& [w, u, v] : es) {
        int a = find(u), b = find(v);
        if (a == b) continue;
        if (par[a] > par[b]) swap(a, b);
        par[a] += par[b];
        par[b] = a;
        cost += w;
        used.emplace_back(w, u, v);
    }
    return {cost, used};
}
