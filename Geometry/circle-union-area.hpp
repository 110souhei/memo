// 円集合の面積および2円の交差面積を計算するライブラリ
struct CircleUnionArea {
    static constexpr long double PI = acosl(-1.0L);
    static constexpr long double EPS = 1e-12L;

    // 円の重複と内包を除いた後のリストを取得
    static vector<tuple<ll,ll,ll>> filter(const vector<tuple<ll,ll,ll>>& c) {
        vector<tuple<ll,ll,ll>> kept;
        for (size_t i = 0; i < c.size(); ++i) {
            ll xi, yi, ri;
            tie(xi, yi, ri) = c[i];
            bool dup = false, inside = false;
            for (size_t j = 0; j < kept.size(); ++j) {
                ll xj, yj, rj;
                tie(xj, yj, rj) = kept[j];
                if (xi == xj && yi == yj && ri == rj) { dup = true; break; }
                __int128 dx = (__int128)xi - xj;
                __int128 dy = (__int128)yi - yj;
                __int128 dist2 = dx*dx + dy*dy;
                __int128 diff = (__int128)rj - ri;
                if (diff >= 0 && dist2 <= diff*diff) { inside = true; break; }
            }
            if (!dup && !inside) kept.emplace_back(xi, yi, ri);
        }
        return kept;
    }

    // 円集合の面積
    static double circle_union_area(vector<tuple<ll,ll,ll>> c) {
        vector<tuple<ll,ll,ll>> circles = filter(c);
        double area = 0.0;
        size_t m = circles.size();
        for (size_t i = 0; i < m; ++i) {
            ll xi, yi, ri;
            tie(xi, yi, ri) = circles[i];
            long double xr = ri;
            vector<pair<long double,long double>> segs;
            bool fully_covered = false;
            for (size_t j = 0; j < m; ++j) if (i != j) {
                ll xj, yj, rj;
                tie(xj, yj, rj) = circles[j];
                long double dx = (long double)xj - xi;
                long double dy = (long double)yj - yi;
                long double d = hypotl(dx, dy);
                if (d >= xr + rj - EPS) continue; // no overlap
                if (d <= fabsl(rj - xr) + EPS) {
                    if (xr <= rj) { fully_covered = true; break; }
                    else continue; // j inside i, no boundary coverage
                }
                // partial overlap
                long double th0 = atan2l(dy, dx);
                long double cosphi = (xr*xr + d*d - rj*rj) / (2.0L * xr * d);
                if (cosphi < -1) cosphi = -1;
                if (cosphi > 1) cosphi = 1;
                long double phi = acosl(cosphi);
                long double a = th0 - phi;
                long double b = th0 + phi;
                // normalize to [0, 2PI)
                a = fmodl(a, 2*PI);
                if (a < 0) a += 2*PI;
                b = fmodl(b, 2*PI);
                if (b < 0) b += 2*PI;
                if (a <= b) segs.emplace_back(a, b);
                else {
                    segs.emplace_back(a, 2*PI);
                    segs.emplace_back(0, b);
                }
            }
            if (fully_covered) continue;
            if (segs.empty()) {
                long double t1 = 0, t2 = 2*PI;
                long double contrib = (xr*xr*(t2 - t1)
                                       + (long double)xi*xr*(sinl(t2)-sinl(t1))
                                       - (long double)yi*xr*(cosl(t2)-cosl(t1))) / 2.0L;
                area += (double)contrib;
                continue;
            }
            sort(segs.begin(), segs.end(),
                 [](const pair<long double,long double>& a,
                    const pair<long double,long double>& b){return a.first < b.first;});
            vector<pair<long double,long double>> merged;
            long double cur_s = segs[0].first, cur_e = segs[0].second;
            for (size_t k = 1; k < segs.size(); ++k) {
                if (segs[k].first <= cur_e + EPS) {
                    if (segs[k].second > cur_e) cur_e = segs[k].second;
                } else {
                    merged.emplace_back(cur_s, cur_e);
                    cur_s = segs[k].first;
                    cur_e = segs[k].second;
                }
            }
            merged.emplace_back(cur_s, cur_e);
            // uncovered intervals
            long double last = 0;
            for (auto [s, e] : merged) {
                if (last < s - EPS) {
                    long double t1 = last, t2 = s;
                    long double contrib = (xr*xr*(t2 - t1)
                                           + (long double)xi*xr*(sinl(t2)-sinl(t1))
                                           - (long double)yi*xr*(cosl(t2)-cosl(t1))) / 2.0L;
                    area += (double)contrib;
                }
                if (e > last) last = e;
            }
            if (last < 2*PI - EPS) {
                long double t1 = last, t2 = 2*PI;
                long double contrib = (xr*xr*(t2 - t1)
                                       + (long double)xi*xr*(sinl(t2)-sinl(t1))
                                       - (long double)yi*xr*(cosl(t2)-cosl(t1))) / 2.0L;
                area += (double)contrib;
            }
        }
        return area;
    }

    // 2円の交差面積
    static double circle_intersection_area(tuple<ll,ll,ll> a, tuple<ll,ll,ll> b) {
        ll x0, y0, r0, x1, y1, r1;
        tie(x0, y0, r0) = a;
        tie(x1, y1, r1) = b;
        long double dx = (long double)x1 - x0;
        long double dy = (long double)y1 - y0;
        long double d = hypotl(dx, dy);
        if (d >= r0 + r1 - EPS) return 0.0;
        if (d <= fabsl(r0 - r1) + EPS) {
            long double mr = min((long double)r0, (long double)r1);
            return (double)(PI * mr * mr);
        }
        long double r0sq = (long double)r0 * r0;
        long double r1sq = (long double)r1 * r1;
        long double alpha = acosl((r0sq + d*d - r1sq) / (2.0L * r0 * d));
        long double beta  = acosl((r1sq + d*d - r0sq) / (2.0L * r1 * d));
        long double area = r0sq * alpha + r1sq * beta
                          - 0.5L * sqrtl( (-d + r0 + r1)
                                          * (d + r0 - r1)
                                          * (d - r0 + r1)
                                          * (d + r0 + r1) );
        return (double)area;
    }
};

// 仕様どおりの自由関数
double circle_union_area(vector<tuple<ll, ll, ll>> c) { return CircleUnionArea::circle_union_area(move(c)); }
double circle_intersection_area(tuple<ll, ll, ll> a, tuple<ll, ll, ll> b) { return CircleUnionArea::circle_intersection_area(a, b); }
