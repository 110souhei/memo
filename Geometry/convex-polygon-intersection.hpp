// 2D 凸多角形の Sutherland–Hodgman クリップと面積計算
// N, M ≤ 2000 を想定して O(NM) で実装

const double EPS = 1e-10;

inline double cross(const pair<double, double>& a,
                    const pair<double, double>& b,
                    const pair<double, double>& c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}

inline pair<double, double> line_intersection(
        const pair<double, double>& p1,
        const pair<double, double>& p2,
        const pair<double, double>& q1,
        const pair<double, double>& q2) {
    double r_x = p2.first - p1.first;
    double r_y = p2.second - p1.second;
    double s_x = q2.first - q1.first;
    double s_y = q2.second - q1.second;
    double denom = r_x * s_y - r_y * s_x;
    if (fabs(denom) < EPS) return p1;            // 平行・重合は無視
    double t = ((q1.first - p1.first) * s_y -
                (q1.second - p1.second) * s_x) / denom;
    return {p1.first + t * r_x, p1.second + t * r_y};
}

// P を Q のすべての辺でクリップした結果を返す（外側が左側にあるとき）
inline vector<pair<double, double>> convex_clip(
        const vector<pair<double, double>>& P_in,
        const vector<pair<double, double>>& Q_in) {
    if (P_in.empty() || Q_in.empty()) return {};

    // Ensure Q is counter‑clockwise
    vector<pair<double, double>> Q = Q_in;
    long long area2 = 0;
    for (size_t i = 0; i < Q.size(); ++i) {
        const auto& a = Q[i];
        const auto& b = Q[(i + 1) % Q.size()];
        area2 += (long long)(a.first) * (long long)(b.second) -
                 (long long)(b.first) * (long long)(a.second);
    }
    if (area2 < 0) reverse(Q.begin(), Q.end());

    vector<pair<double, double>> poly = P_in;
    size_t m = Q.size();
    for (size_t i = 0; i < m && !poly.empty(); ++i) {
        auto A = Q[i];
        auto B = Q[(i + 1) % m];
        vector<pair<double, double>> out;
        size_t n = poly.size();
        for (size_t j = 0; j < n; ++j) {
            auto P1 = poly[j];
            auto P2 = poly[(j + 1) % n];
            bool in1 = cross(A, B, P1) >= -EPS;
            bool in2 = cross(A, B, P2) >= -EPS;
            if (in1 && in2) {                       // inside → inside
                out.push_back(P2);
            } else if (in1 && !in2) {                // inside → outside
                out.push_back(line_intersection(A, B, P1, P2));
            } else if (!in1 && in2) {                // outside → inside
                out.push_back(line_intersection(A, B, P1, P2));
                out.push_back(P2);
            }                                       // outside → outside : nothing
        }
        poly.swap(out);
    }
    return poly;
}

// Convex Clip の結果の面積。空多角形なら 0 を返す
inline double convex_intersection_area(
        const vector<pair<double, double>>& P,
        const vector<pair<double, double>>& Q) {
    vector<pair<double, double>> I = convex_clip(P, Q);
    size_t n = I.size();
    if (n < 3) return 0.0;
    double area = 0.0;
    for (size_t i = 0; i < n; ++i) {
        const auto& a = I[i];
        const auto& b = I[(i + 1) % n];
        area += a.first * b.second - b.first * a.second;
    }
    return fabs(area) * 0.5;
}
