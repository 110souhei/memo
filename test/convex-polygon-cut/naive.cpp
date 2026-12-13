// 直線切断で得られる多角形をすべて列挙して凸包にして面積・重心を求める
#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;
struct Point{
    double x, y;
    bool operator<(Point const& other) const{
        if (fabs(x - other.x) > EPS) return x < other.x;
        return y < other.y - EPS;
    }
};

// cross product (b-a) × (c-a)
double cross(const Point& a, const Point& b, const Point& c){
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

// 判定: p が平面 a→b の左側か
bool left_of(const Point& a, const Point& b, const Point& p){
    return cross(a,b,p) >= -EPS;
}

// 点が凸多角形 poly 内（または境界）にあるか
bool inside_convex(const vector<Point>& poly, const Point& p){
    int n = poly.size();
    for(int i=0;i<n;i++){
        int j=(i+1)%n;
        if(cross(poly[i],poly[j],p) < -EPS) return false;
    }
    return true;
}

// 無限直線 a→b と c→d の交点 (交わらない場合は false)
// 交点は a + t*(b-a) で与えられる
bool line_intersection(const Point& a, const Point& b,
                       const Point& c, const Point& d,
                       Point& out){
    double A1 = b.x - a.x, B1 = b.y - a.y;
    double A2 = d.x - c.x, B2 = d.y - c.y;
    double denom = A1*B2 - B1*A2;
    if(fabs(denom) < EPS) return false; // parallel
    double num = (c.x - a.x)*B2 - (c.y - a.y)*A2;
    double t = num / denom;
    out.x = a.x + t*A1;
    out.y = a.y + t*B1;
    return true;
}

// convex hull (monotone chain), collinear points removed
vector<Point> convex_hull(vector<Point> pts){
    sort(pts.begin(), pts.end());
    int m = pts.size();
    if(m <= 1) return pts;
    vector<Point> lower, upper;
    for(const auto& p: pts){
        while(lower.size()>=2 && cross(lower[lower.size()-2], lower[lower.size()-1], p) <= EPS)
            lower.pop_back();
        lower.push_back(p);
    }
    for(int i=m-1;i>=0;--i){
        const auto& p = pts[i];
        while(upper.size()>=2 && cross(upper[upper.size()-2], upper[upper.size()-1], p) <= EPS)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

// 面積と重心を計算（正しい分母 6A を使用）
pair<double, pair<double,double>> area_centroid(const vector<Point>& poly){
    int n=poly.size();
    if(n<3) return {0.0,{0.0,0.0}};
    double area2 = 0;
    double cx=0, cy=0;
    for(int i=0;i<n;i++){
        int j=(i+1)%n;
        double crossp = poly[i].x*poly[j].y - poly[j].x*poly[i].y;
        area2 += crossp;
        cx += (poly[i].x+poly[j].x)*crossp;
        cy += (poly[i].y+poly[j].y)*crossp;
    }
    double areaSigned = area2*0.5;
    double absArea = fabs(areaSigned);
    if(absArea < 1e-18) return {0.0,{0.0,0.0}};
    double Cx = cx/(6.0*absArea);
    double Cy = cy/(6.0*absArea);
    return {absArea, {Cx, Cy}};
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int N;
        cin>>N;
        vector<Point> poly(N);
        for(int i=0;i<N;i++){
            double x,y; cin>>x>>y;
            poly[i]={x,y};
        }
        int M; cin>>M;
        vector<pair<Point,Point>> cuts(M);
        for(int i=0;i<M;i++){
            double ax,ay,bx,by;
            cin>>ax>>ay>>bx>>by;
            cuts[i]={{ax,ay},{bx,by}};
        }

        vector<Point> cand;
        // vertices
        for(auto &p: poly) cand.push_back(p);

        // edge ⟂ cut intersection
        for(auto &cut: cuts){
            Point a=cut.first, b=cut.second;
            for(int i=0;i<N;i++){
                Point c=poly[i];
                Point d=poly[(i+1)%N];
                Point inter;
                if(line_intersection(a,b,c,d,inter)){
                    cand.push_back(inter);
                }
            }
        }
        // cut lines pair intersection
        for(int i=0;i<M;i++){
            for(int j=i+1;j<M;j++){
                Point a=cuts[i].first, b=cuts[i].second;
                Point c=cuts[j].first, d=cuts[j].second;
                Point inter;
                if(line_intersection(a,b,c,d,inter)){
                    cand.push_back(inter);
                }
            }
        }

        // filter
        vector<Point> kept;
        for(const auto& p: cand){
            bool ok=true;
            if(!inside_convex(poly,p)) ok=false;
            for(auto &cut: cuts){
                if(!left_of(cut.first,cut.second,p)) {ok=false;break;}
            }
            if(ok) kept.push_back(p);
        }

        // hull
        vector<Point> hull = convex_hull(kept);

        auto res = area_centroid(hull);
        double area = res.first;
        cout.setf(ios::fixed); cout<<setprecision(9);
        cout<<area<<"\n";
        if(area > 1e-9){
            cout<<res.second.first<<" "<<res.second.second<<"\n";
        }
    }
    return 0;
}
