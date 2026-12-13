// 円に最大数の点を入れる関数（角度スワップで解く）

int max_points_in_circle(const vector<pair<double, double>>& pts, double R) {
    int n = (int)pts.size();
    if (n == 0) return 0;
    int best = 1;
    const double PI = acos(-1.0);
    const double TWO_PI = 2.0 * PI;
    const double EPS_ANGLE = 1e-9;      // tie-breaking tolerance for angles
    const double EPS_DIST = 1e-8;      // distance tolerance
    const double R2 = 2.0 * R;         // 2R

    for (int i = 0; i < n; ++i) {
        vector<pair<double, int>> ev;  // angle, +1(start)/-1(end)

        for (int j = 0; j < n; ++j) {
            if (i == j) continue;

            double dx = pts[j].first  - pts[i].first;
            double dy = pts[j].second - pts[i].second;
            double d2 = dx * dx + dy * dy;
            double d  = sqrt(d2);

            if (d > R2 + EPS_DIST) continue;

            if (d < 1e-9) {   // duplicate point -> full circle
                ev.emplace_back(0.0, +1);
                ev.emplace_back(TWO_PI, -1);
                continue;
            }

            double base = atan2(dy, dx);
            double t = d / R2;
            if (t > 1.0) t = 1.0;
            if (t < -1.0) t = -1.0;
            double delta = acos(t);

            double start = base - delta;
            double end   = base + delta;

            start = fmod(start, TWO_PI);
            if (start < 0.0) start += TWO_PI;
            end   = fmod(end, TWO_PI);
            if (end   < 0.0) end   += TWO_PI;

            if (start <= end) {
                ev.emplace_back(start, +1);
                ev.emplace_back(end,   -1);
            } else { // wrap around
                ev.emplace_back(start, +1);
                ev.emplace_back(TWO_PI, -1);
                ev.emplace_back(0.0, +1);
                ev.emplace_back(end,   -1);
            }
        }

        sort(ev.begin(), ev.end(), [&](const pair<double,int>& a,
                                        const pair<double,int>& b) {
            if (fabs(a.first - b.first) > EPS_ANGLE) return a.first < b.first;
            return a.second > b.second;          // start (+1) before end (-1)
        });

        int cnt = 1;           // point i itself
        for (auto &e : ev) {
            cnt += e.second;
            if (cnt > best) best = cnt;
        }

        if (best == n) return best;   // early exit if all points are covered
    }
    return best;
}
