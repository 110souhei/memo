// 単純多角形 (各々反時計回り、整数座標) の和集合の面積。O(E^2 log E) (E は辺の総数)
// 各辺について、他の多角形に覆われている区間を求め、覆われていない部分だけを cross(A, B) / 2 で足す (KACTL の polyUnion)。
// 同じ向きに重なる辺は番号の小さい多角形だけが受け持ち、逆向きに重なる辺は打ち消し合う。
double polygon_union_area(const vector<vector<pair<long long, long long>>>& ps) {
    using Pt = pair<long long, long long>;
    auto cross = [](const Pt& o, const Pt& a, const Pt& b) {
        return (__int128)(a.first - o.first) * (b.second - o.second) - (__int128)(a.second - o.second) * (b.first - o.first);
    };
    auto sgn = [](__int128 v) { return (v > 0) - (v < 0); };
    double total = 0;
    int k = ps.size();
    for (int i = 0; i < k; i++) {
        int ni = ps[i].size();
        for (int v = 0; v < ni; v++) {
            const Pt &A = ps[i][v], &B = ps[i][(v + 1) % ni];
            double ex = B.first - A.first, ey = B.second - A.second, len2 = ex * ex + ey * ey;
            if (len2 == 0) continue;
            auto rat = [&](const Pt& X) { return ((X.first - A.first) * ex + (X.second - A.second) * ey) / len2; };
            vector<pair<double, int>> segs = {{0, 0}, {1, 0}};
            for (int j = 0; j < k; j++) {
                if (j == i) continue;
                int nj = ps[j].size();
                for (int u = 0; u < nj; u++) {
                    const Pt &C = ps[j][u], &D = ps[j][(u + 1) % nj];
                    int sc = sgn(cross(A, B, C)), sd = sgn(cross(A, B, D));
                    if (sc != sd) {
                        double sa = (double)cross(C, D, A), sb = (double)cross(C, D, B);
                        if (min(sc, sd) < 0) segs.emplace_back(sa / (sa - sb), sgn(sc - sd));
                    } else if (sc == 0 && sd == 0 && j < i &&
                               (__int128)(D.first - C.first) * (B.first - A.first) + (__int128)(D.second - C.second) * (B.second - A.second) > 0) {
                        segs.emplace_back(rat(C), 1);
                        segs.emplace_back(rat(D), -1);
                    }
                }
            }
            sort(segs.begin(), segs.end());
            for (auto& s : segs) s.first = min(max(s.first, 0.0), 1.0);
            double uncovered = 0;
            int cnt = segs[0].second;
            for (size_t t = 1; t < segs.size(); t++) {
                if (cnt == 0) uncovered += segs[t].first - segs[t - 1].first;
                cnt += segs[t].second;
            }
            total += (double)((__int128)A.first * B.second - (__int128)A.second * B.first) * uncovered;
        }
    }
    return total / 2;
}
