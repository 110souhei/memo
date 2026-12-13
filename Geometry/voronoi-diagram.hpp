// Voronoi cells clipped to a square [-B,B]^2
typedef pair<long long,long long> IPoint;
typedef pair<double,double> DPoint;
const double EPS = 1e-9;

// 1D value of point in the half‑plane ax+by+c <= 0
inline double value(const DPoint& p, double a, double b, double c){
    return a*p.first + b*p.second + c;
}

// Intersection of segment p->q with line a*x+b*y+c=0
inline DPoint intersect(const DPoint& p, const DPoint& q, double a, double b, double c){
    double fp = value(p,a,b,c);
    double fq = value(q,a,b,c);
    double t = fp / (fp - fq);
    return {p.first + t*(q.first - p.first),
            p.second + t*(q.second - p.second)};
}

// Deduplicate consecutive vertices that are too close
inline vector<DPoint> dedup(const vector<DPoint>& poly){
    vector<DPoint> res;
    for(const auto& v: poly){
        if(res.empty() || hypot(v.first-res.back().first, v.second-res.back().second)>EPS)
            res.push_back(v);
    }
    // If first and last became equal
    if(res.size()>1 && hypot(res.front().first-res.back().first,
                             res.front().second-res.back().second)<=EPS)
        res.pop_back();
    return res;
}

// Clip polygon by half‑plane a*x+b*y+c <= 0
inline vector<DPoint> clip_polygon(const vector<DPoint>& poly, double a, double b, double c){
    vector<DPoint> res;
    int m = poly.size();
    if(m==0) return res;
    for(int i=0;i<m;i++){
        DPoint p = poly[i];
        DPoint q = poly[(i+1)%m];
        double fp = value(p,a,b,c);
        double fq = value(q,a,b,c);
        bool inp = fp <= EPS;
        bool inq = fq <= EPS;
        if(inp && inq){
            res.push_back(q);
        }else if(inp && !inq){
            res.push_back(intersect(p,q,a,b,c));
        }else if(!inp && inq){
            res.push_back(intersect(p,q,a,b,c));
            res.push_back(q);
        }
    }
    return res;
}

// Main function
inline vector<vector<DPoint>> voronoi_cells(const vector<IPoint>& sites, double B){
    int n = sites.size();
    vector<vector<DPoint>> cells;
    cells.resize(n);
    if(n==0) return cells;
    // Precompute box corners in CCW order
    vector<DPoint> box = {{-B,-B},{B,-B},{B,B},{-B,B}};
    for(int i=0;i<n;i++){
        if(n==1){
            cells[i] = box;
            continue;
        }
        vector<DPoint> poly = box;
        for(int j=0;j<n;j++){
            if(i==j) continue;
            ll xi = sites[i].first, yi = sites[i].second;
            ll xj = sites[j].first, yj = sites[j].second;
            double a = 2.0*(xj - xi);
            double b = 2.0*(yj - yi);
            double c = (double)(xi*xi + yi*yi - xj*xj - yj*yj);
            if(poly.empty()) break;
            vector<DPoint> newPoly = clip_polygon(poly,a,b,c);
            if(newPoly.size()>=3){
                poly.swap(newPoly);
            } // else keep old poly
        }
        poly = dedup(poly);
        cells[i] = poly;
    }
    return cells;
}
