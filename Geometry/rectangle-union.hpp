// 軸に平行な長方形 {xl, yl, xr, yr} ([xl, xr) × [yl, yr)) が j 枚以上重なる部分の面積。res[j] (1 <= j <= k)、res[0] は 0
// x で走査し、y を座標圧縮したセグメント木で O(N k log N)。空の長方形は無視する
vector<long long> rectangle_cover_areas(const vector<array<long long, 4>>& rects, int k) {
    vector<long long> res(k + 1, 0);
    vector<array<long long, 4>> rs;
    for (auto& r : rects) {
        if (r[0] < r[2] && r[1] < r[3]) rs.push_back(r);
    }
    int n = rs.size();
    k = min(k, n);   // n 枚より多くは重ならない
    if (k <= 0) return res;
    vector<long long> ys;
    for (auto& r : rs) ys.push_back(r[1]), ys.push_back(r[3]);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = ys.size() - 1, sz = 1;
    while (sz < m) sz <<= 1;
    vector<long long> w(2 * sz, 0);   // 節点の区間の y の長さ
    for (int i = 0; i < m; i++) w[sz + i] = ys[i + 1] - ys[i];
    for (int i = sz - 1; i > 0; i--) w[i] = w[2 * i] + w[2 * i + 1];
    // cnt[i]: 節点 i の区間ちょうどに足された枚数 (子に伝えない)
    // len[i * k + j - 1]: 節点 i の区間のうち、i 以下の cnt だけで j 枚以上覆われた長さ
    vector<int> cnt(2 * sz, 0);
    vector<long long> len(2 * sz * k, 0);
    auto pull = [&](int i) {
        for (int j = 1; j <= k; j++) {
            long long& x = len[i * k + j - 1];
            if (cnt[i] >= j) x = w[i];
            else if (i >= sz) x = 0;
            else x = len[2 * i * k + j - cnt[i] - 1] + len[(2 * i + 1) * k + j - cnt[i] - 1];
        }
    };
    auto add = [&](int l, int r, int v) {
        l += sz, r += sz;
        int l0 = l, r0 = r - 1;
        while (l < r) {
            if (l & 1) cnt[l] += v, pull(l), l++;
            if (r & 1) --r, cnt[r] += v, pull(r);
            l >>= 1, r >>= 1;
        }
        for (l0 >>= 1, r0 >>= 1; l0 > 0; l0 >>= 1, r0 >>= 1) {
            pull(l0);
            if (r0 != l0) pull(r0);
        }
    };
    struct Event {
        long long x;
        int l, r, v;
    };
    vector<Event> ev;
    for (auto& r : rs) {
        int l = lower_bound(ys.begin(), ys.end(), r[1]) - ys.begin();
        int u = lower_bound(ys.begin(), ys.end(), r[3]) - ys.begin();
        ev.push_back({r[0], l, u, 1});
        ev.push_back({r[2], l, u, -1});
    }
    sort(ev.begin(), ev.end(), [](const Event& a, const Event& b) { return a.x < b.x; });
    for (int i = 0; i + 1 < (int)ev.size(); i++) {
        add(ev[i].l, ev[i].r, ev[i].v);
        long long dx = ev[i + 1].x - ev[i].x;
        if (dx == 0) continue;
        for (int j = 1; j <= k; j++) res[j] += len[k + j - 1] * dx;
    }
    return res;
}

// k 枚以上 (既定では 1 枚以上 = 和集合) 重なる部分の面積。O(N k log N)
long long rectangle_union_area(const vector<array<long long, 4>>& rects, int k = 1) {
    int n = 0;
    for (auto& r : rects) n += r[0] < r[2] && r[1] < r[3];
    if (k > n) return 0;
    return rectangle_cover_areas(rects, k)[k];
}
