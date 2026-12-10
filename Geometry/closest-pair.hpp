// 整数座標の点の最近点対 (点は 2 個以上)。{距離の 2 乗, i, j} (i, j は点の番号)。O(N log N)
tuple<long long, int, int> closest_pair(const vector<pair<long long, long long>>& p) {
    int n = p.size();
    vector<int> id(n), buf(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) { return p[a] < p[b]; });
    long long best = LLONG_MAX;
    int bi = -1, bj = -1;
    auto upd = [&](int a, int b) {
        long long dx = p[a].first - p[b].first, dy = p[a].second - p[b].second;
        long long d = dx * dx + dy * dy;
        if (d < best) best = d, bi = a, bj = b;
    };
    auto by_y = [&](int a, int b) { return p[a].second < p[b].second; };
    // [l, r) を解き、終わったら y 座標の順に並べ替えておく
    auto rec = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 3) {
            for (int i = l; i < r; i++) {
                for (int j = i + 1; j < r; j++) upd(id[i], id[j]);
            }
            sort(id.begin() + l, id.begin() + r, by_y);
            return;
        }
        int m = (l + r) / 2;
        long long xm = p[id[m]].first;
        self(self, l, m), self(self, m, r);
        inplace_merge(id.begin() + l, id.begin() + m, id.begin() + r, by_y);
        int k = 0;   // 中央の線に近い点 (y の順)
        for (int i = l; i < r; i++) {
            long long dx = p[id[i]].first - xm;
            if (dx * dx >= best) continue;
            for (int j = k - 1; j >= 0; j--) {
                long long dy = p[id[i]].second - p[buf[j]].second;
                if (dy * dy >= best) break;
                upd(id[i], buf[j]);
            }
            buf[k++] = id[i];
        }
    };
    rec(rec, 0, n);
    return {best, bi, bj};
}
