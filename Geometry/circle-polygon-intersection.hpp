// Geometry/circle-polygon-intersection.hpp
// 円と単純多角形の交差面積を計算 (O(N) )

static inline double dot(const pair<double,double>& a,
                        const pair<double,double>& b){
    return a.first*b.first + a.second*b.second;
}
static inline double cross(const pair<double,double>& a,
                           const pair<double,double>& b){
    return a.first*b.second - a.second*b.first;
}
static inline pair<double,double> sub(const pair<double,double>& a,
                                      const pair<double,double>& b){
    return {a.first - b.first, a.second - b.second};
}
static inline pair<double,double> add(const pair<double,double>& a,
                                      const pair<double,double>& b){
    return {a.first + b.first, a.second + b.second};
}
static inline pair<double,double> mul(const pair<double,double>& a, double k){
    return {a.first*k, a.second*k};
}

namespace {
    // 円に対する辺の寄与
    double segment_area(const pair<double,double>& a,
                        const pair<double,double>& b,
                        double r){
        const double EPS = 1e-10;
        double r2 = r*r;
        auto inside = [&](const pair<double,double>& p){
            return dot(p,p) < r2 - EPS;
        };
        auto oncircle = [&](const pair<double,double>& p){
            return fabs(dot(p,p) - r2) <= EPS;
        };

        pair<double,double> d = sub(b,a);
        double A = dot(d,d);
        if (A < EPS) return 0.0;               // 短い辺
        double B = 2.0 * dot(a,d);
        double C = dot(a,a) - r2;
        double disc = B*B - 4*A*C;
        if (disc < 0.0) disc = 0.0;

        vector<pair<double,pair<double,double>>> pts;
        pts.push_back({0.0, a});
        pts.push_back({1.0, b});

        if (disc > EPS){
            double sqrt_disc = sqrt(disc);
            double t1 = (-B - sqrt_disc)/(2*A);
            double t2 = (-B + sqrt_disc)/(2*A);
            if (t1 > EPS && t1 < 1.0-EPS){
                pair<double,double> p = add(a, mul(d, t1));
                pts.push_back({t1, p});
            }
            if (t2 > EPS && t2 < 1.0-EPS){
                pair<double,double> p = add(a, mul(d, t2));
                pts.push_back({t2, p});
            }
        }

        sort(pts.begin(), pts.end(),
             [](const pair<double,pair<double,double>>& p,
                const pair<double,pair<double,double>>& q){
                return p.first < q.first;
             });

        double area = 0.0;
        for (size_t i=0;i+1<pts.size();++i){
            auto p = pts[i].second;
            auto q = pts[i+1].second;
            bool in_p  = inside(p);
            bool in_q  = inside(q);
            bool on_p  = oncircle(p);
            bool on_q  = oncircle(q);

            // Triangle area when both points are inside, or one inside and one on circle,
            // or both on circle (a chord inside the circle).
            bool use_triangle = (in_p && in_q) || (in_p && on_q) || (on_p && in_q) || (on_p && on_q);

            if (use_triangle){
                area += 0.5 * cross(p,q);          // 三角形面積
            }else{
                double ang = atan2(cross(p,q), dot(p,q));
                area += 0.5 * r2 * ang;             // 業績面積
            }
        }
        return area;
    }
}

inline double circle_polygon_area(pair<double,double> c,
                                   double r,
                                   const vector<pair<double,double>>& P){
    if (r <= 0.0 || P.size() < 3) return 0.0;
    double total = 0.0;
    pair<double,double> prev = P.back();
    for (const auto& cur : P){
        pair<double,double> a = sub(prev, c);
        pair<double,double> b = sub(cur , c);
        total += segment_area(a, b, r);
        prev = cur;
    }
    return fabs(total);
}
