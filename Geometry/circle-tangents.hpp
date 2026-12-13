// Geometry/circle-tangents.hpp
// 円に対する接線・交点計算
struct Circle {
    double x, y, r;
};

const double EPS = 1e-9;

// 接線の点集合: 接点が存在ない場合は空ベクタ
inline vector<pair<double, double>> tangent_points(pair<double, double> p, Circle c) {
    double dx = p.first - c.x;
    double dy = p.second - c.y;
    double d2 = dx * dx + dy * dy;
    double r = c.r;
    if (d2 <= EPS) return {};                    // centerと点が重なれば内側
    if (d2 < r * r - EPS) return {};             // 点が円内部
    double d = sqrt(d2);
    double theta = atan2(dy, dx);                 // 中心から点への角度
    vector<pair<double, double>> res;
    if (fabs(d - r) <= EPS) {                    // 点が円上
        res.emplace_back(c.x + r * cos(theta),
                         c.y + r * sin(theta));
        return res;
    }
    double alpha = acos(r / d);                   // 角度差
    double t1 = theta + alpha;
    double t2 = theta - alpha;
    res.emplace_back(c.x + r * cos(t1), c.y + r * sin(t1));
    res.emplace_back(c.x + r * cos(t2), c.y + r * sin(t2));
    return res;
}

// 円の交点集合: 0,1,2点
inline vector<pair<double, double>> circle_intersection(Circle a, Circle b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double d2 = dx * dx + dy * dy;
    double r1 = a.r, r2 = b.r;
    if (d2 <= EPS) { // 同心
        if (fabs(r1 - r2) <= EPS) return {}; // 同一円
        return {}; // 内包関係
    }
    double d = sqrt(d2);
    double sum = r1 + r2;
    double diff = fabs(r1 - r2);
    if (d > sum + EPS || d < diff - EPS) return {}; // 外部または内部で接点なし
    double a_len = (r1 * r1 - r2 * r2 + d2) / (2.0 * d);
    double h2 = r1 * r1 - a_len * a_len;
    if (h2 < -EPS) return {}; // 数値誤差
    if (h2 < 0) h2 = 0;
    double h = sqrt(h2);
    double xm = a.x + a_len * dx / d;
    double ym = a.y + a_len * dy / d;
    if (fabs(h) <= EPS) { // 1点
        return { { xm, ym } };
    }
    double rx = -dy * (h / d);
    double ry =  dx * (h / d);
    return { { xm + rx, ym + ry }, { xm - rx, ym - ry } };
}

// 円の共通接線集合: (接点 on a, 接点 on b) のペアで返す
inline vector<pair<pair<double, double>, pair<double, double>>> common_tangents(Circle a, Circle b) {
    vector<pair<pair<double, double>, pair<double, double>>> res;
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double d2 = dx * dx + dy * dy;
    if (d2 <= EPS) { // 同心
        if (fabs(a.r - b.r) <= EPS) return {}; // 同一円
        return {}; // 同心だが半径不等なら接線なし
    }
    double d = sqrt(d2);
    double sum = a.r + b.r;
    double diff = fabs(a.r - b.r);
    if (d < diff - EPS) return {}; // 内包関係または外部に接点なし

    // 方向ベクトル
    double theta0 = atan2(dy, dx);

    auto same = [](const pair<double,double>& p1, const pair<double,double>& p2) {
        return hypot(p1.first - p2.first, p1.second - p2.second) <= EPS;
    };

    // すべての符号組み合わせを試す
    for (int s1 : {1, -1}) {
        for (int s2 : {1, -1}) {
            double R = s1 * a.r - s2 * b.r;
            if (fabs(R) > d + EPS) continue;
            double cos_alpha = R / d;
            if (cos_alpha > 1.0) cos_alpha = 1.0;
            if (cos_alpha < -1.0) cos_alpha = -1.0;
            double alpha = acos(cos_alpha);
            for (int t : {1, -1}) {
                double theta = theta0 + t * alpha;
                double nx = cos(theta), ny = sin(theta);
                double p1x = a.x - s1 * a.r * nx;
                double p1y = a.y - s1 * a.r * ny;
                double p2x = b.x - s2 * b.r * nx;
                double p2y = b.y - s2 * b.r * ny;
                bool dup = false;
                for (auto& ex : res) {
                    if (same(ex.first, {p1x, p1y}) && same(ex.second, {p2x, p2y})) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) res.push_back({{p1x,p1y},{p2x,p2y}});
            }
        }
    }
    return res;
}
