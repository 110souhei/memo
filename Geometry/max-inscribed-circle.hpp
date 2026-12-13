// Geometry/max-inscribed-circle.hpp
// 内接円の最大半径を求めるヘッダー

struct Line {
    double a, b, c;          // a*x + b*y + c = 0
};

static inline pair<double,double> intersect(const Line& l1, const Line& l2) {
    double det = l1.a * l2.b - l2.a * l1.b;
    double x = (l1.b * l2.c - l2.b * l1.c) / det;
    double y = (l1.c * l2.a - l2.c * l1.a) / det;
    return {x, y};
}

constexpr double EPS = 1e-12;

static inline bool inside(const Line& l, double x, double y) {
    return l.a * x + l.b * y + l.c >= -EPS;
}

// Half‑plane intersection in sorted order of normal angles.
static inline bool feasible_sorted(const vector<Line>& lines) {
    deque<Line> dq;
    for (const Line& L : lines) {
        while (dq.size() >= 2) {
            auto p = intersect(dq[dq.size() - 2], dq[dq.size() - 1]);
            if (!inside(L, p.first, p.second))
                dq.pop_back();
            else break;
        }
        while (dq.size() >= 2) {
            auto p = intersect(dq[0], dq[1]);
            if (!inside(L, p.first, p.second))
                dq.pop_front();
            else break;
        }
        dq.push_back(L);
    }
    while (dq.size() >= 3) {
        auto p = intersect(dq[dq.size() - 2], dq[dq.size() - 1]);
        if (!inside(dq[0], p.first, p.second))
            dq.pop_back();
        else break;
    }
    while (dq.size() >= 3) {
        auto p = intersect(dq[0], dq[1]);
        if (!inside(dq.back(), p.first, p.second))
            dq.pop_front();
        else break;
    }
    return dq.size() >= 3;
}

// public API
double max_inscribed_radius(const vector<pair<long long, long long>>& inputP) {
    int n = (int)inputP.size();
    if (n < 3) return 0.0;

    // Bounding box for upper bound.
    double xmin = inputP[0].first, xmax = inputP[0].first;
    double ymin = inputP[0].second, ymax = inputP[0].second;
    for (int i = 1; i < n; ++i) {
        xmin = min(xmin, (double)inputP[i].first);
        xmax = max(xmax, (double)inputP[i].first);
        ymin = min(ymin, (double)inputP[i].second);
        ymax = max(ymax, (double)inputP[i].second);
    }
    double lo = 0.0;
    double hi = max(xmax - xmin, ymax - ymin);

    // 反時計回りの凸多角形の辺は法線の角度順に並んでいるので、角度が最小の辺から回せばソートは要らない (1 回の判定が O(N))
    int start = 0;
    double best = 1e18;
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        double ang = atan2(double(inputP[j].first - inputP[i].first), -double(inputP[j].second - inputP[i].second));
        if (ang < best) best = ang, start = i;
    }

    auto build_lines = [&](double r) {
        vector<Line> lines;
        lines.reserve(n);
        for (int t = 0; t < n; ++t) {
            int i = (start + t) % n;
            int j = (i + 1) % n;
            double dx = double(inputP[j].first - inputP[i].first);
            double dy = double(inputP[j].second - inputP[i].second);
            double A = -dy;
            double B =  dx;
            double len = hypot(A, B);
            double C = -(A * inputP[i].first + B * inputP[i].second);
            lines.push_back({A, B, C - r * len});
        }
        return lines;
    };

    for (int it = 0; it < 100; ++it) {
        double mid = (lo + hi) * 0.5;
        auto lines = build_lines(mid);
        if (feasible_sorted(lines))
            lo = mid;   // radius can be increased
        else
            hi = mid;   // must shrink
    }
    return lo;
}
