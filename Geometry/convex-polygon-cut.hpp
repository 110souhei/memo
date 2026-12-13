// 2D 凸多角形を線で切った後の左側（辺含む）を返す関数と面積・重心計算
struct convexPolygonCut {
    using Pt = pair<double,double>;
    static constexpr double EPS = 1e-12;

    // cross product of (b-a) and (c-a)
    static double cross(const Pt& a, const Pt& b, const Pt& c) {
        return (b.first - a.first) * (c.second - a.second)
             - (b.second - a.second) * (c.first - a.first);
    }

    // points of the polygon clipped by the left side of a -> b
    static vector<Pt> convex_cut(const vector<Pt>& P, Pt a, Pt b) {
        int n = (int)P.size();
        if (n == 0) return {};
        vector<Pt> res;
        // determine side for each vertex
        auto side = [&](const Pt& p) {
            return cross(a, b, p);
        };
        for (int i = 0; i < n; ++i) {
            const Pt& curr = P[i];
            const Pt& next = P[(i + 1) % n];
            double s = side(curr);
            double t = side(next);
            bool currIn = s >= -EPS;
            bool nextIn = t >= -EPS;
            if (currIn) res.push_back(curr);
            if (s * t < 0.0) {           // sign change => intersection
                double u = s / (s - t); // 0<u<1
                Pt inter{
                    curr.first + u * (next.first  - curr.first),
                    curr.second + u * (next.second - curr.second)
                };
                res.push_back(inter);
            }
        }
        // merge close points
        vector<Pt> out;
        if (!res.empty()) out.push_back(res[0]);
        for (size_t i = 1; i < res.size(); ++i) {
            double dx = res[i].first  - out.back().first;
            double dy = res[i].second - out.back().second;
            if (dx * dx + dy * dy > EPS * EPS) {
                out.push_back(res[i]);
            }
        }
        // close the polygon
        if (out.size() > 1) {
            double dx = out.front().first  - out.back().first;
            double dy = out.front().second - out.back().second;
            if (dx * dx + dy * dy <= EPS * EPS) out.pop_back();
        }
        return out;
    }

    // area of a (counter‑clockwise) polygon
    static double polygon_area(const vector<Pt>& P) {
        int n = (int)P.size();
        if (n < 3) return 0.0;
        double s = 0.0;
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            s += P[i].first * P[j].second - P[j].first * P[i].second;
        }
        return fabs(s) * 0.5;
    }

    // centroid of a polygon with positive area
    static Pt polygon_centroid(const vector<Pt>& P) {
        int n = (int)P.size();
        if (n < 3) return {0, 0};
        double area2 = 0.0;
        double cxNum = 0.0, cyNum = 0.0;
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            double cross = P[i].first * P[j].second - P[j].first * P[i].second;
            area2 += cross;
            cxNum += (P[i].first + P[j].first) * cross;
            cyNum += (P[i].second + P[j].second) * cross;
        }
        double area = area2 * 0.5;
        if (fabs(area) < 1e-18) return {0, 0};
        double inv = 1.0 / (6.0 * area);
        return {cxNum * inv, cyNum * inv};
    }
};

// 仕様どおりの自由関数
vector<pair<double, double>> convex_cut(const vector<pair<double, double>>& P, pair<double, double> a, pair<double, double> b) { return convexPolygonCut::convex_cut(P, a, b); }
double polygon_area(const vector<pair<double, double>>& P) { return convexPolygonCut::polygon_area(P); }
pair<double, double> polygon_centroid(const vector<pair<double, double>>& P) { return convexPolygonCut::polygon_centroid(P); }
