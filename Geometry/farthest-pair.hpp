tuple<long long, int, int> farthest_pair(const vector<pair<long long, long long>>& p) {
    int n = p.size();
    if (n <= 1) return {0, n - 1, n - 1};
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) { return p[a] < p[b]; });
    if (p[id[0]] == p[id[n - 1]]) return {0, id[0], id[1]};   // 全部同じ点
    // ベクトル ab と cd の外積
    auto cross = [&](int a, int b, int c, int d) {
        return (p[b].first - p[a].first) * (p[d].second - p[c].second) - (p[b].second - p[a].second) * (p[d].first - p[c].first);
    };
    // 凸包 (反時計回り、辺上の点は除く)。h[0] が左端、h[r] が右端
    vector<int> h;
    auto add = [&](int v, int t) {
        while ((int)h.size() > t && cross(h[h.size() - 2], h.back(), h.back(), v) <= 0) h.pop_back();
        h.push_back(v);
    };
    id.erase(unique(id.begin(), id.end(), [&](int a, int b) { return p[a] == p[b]; }), id.end());
    n = id.size();
    for (int i = 0; i < n; i++) add(id[i], 1);
    int r = (int)h.size() - 1;
    for (int i = n - 2; i >= 0; i--) add(id[i], r + 1);
    h.pop_back();
    // 平行な 2 直線で挟みながら半周する
    int m = h.size();
    long long best = -1;
    int bi = -1, bj = -1;
    for (int t = 0, i = 0, j = r; t < m; t++) {
        long long dx = p[h[i]].first - p[h[j]].first, dy = p[h[i]].second - p[h[j]].second;
        long long d = dx * dx + dy * dy;
        if (d > best) best = d, bi = h[i], bj = h[j];
        int ni = i + 1 < m ? i + 1 : 0, nj = j + 1 < m ? j + 1 : 0;
        if (cross(h[i], h[ni], h[j], h[nj]) < 0) i = ni;
        else j = nj;
    }
    return {best, bi, bj};
}
