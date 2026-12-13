// ブルートフォースで Voronoi 細分を計算し、そのセル面積を出力する
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static const double eps = 1e-9;
static const double denom_eps = 1e-12;

// 4 角のボックス（-B,-B),(B,-B),(B,B),(-B,B）を生成
static vector<pair<double,double>> box_polygon(double B) {
    return {
        {-B,-B},
        { B,-B},
        { B, B},
        {-B, B}
    };
}

// 与えられたサイト i の Voronoi 細胞を計算（N ≤ 8 など小さいケース用）
static vector<pair<double,double>>
voronoi_cell(const vector<pair<ll,ll>>& sites, int i, double B)
{
    if(sites.size()==1) return box_polygon(B);

    vector<pair<double,double>> poly = box_polygon(B);

    const ll xi = sites[i].first, yi = sites[i].second;
    for(size_t j=0;j<sites.size();++j) if(j!=i){
        const ll xj = sites[j].first, yj = sites[j].second;
        double ux = double(xj - xi);
        double uy = double(yj - yi);
        double t = (double(xj)*xj + double(yj)*yj - double(xi)*xi - double(yi)*yi) * 0.5;

        vector<pair<double,double>> newpoly;
        if(poly.empty()) break;
        size_t m = poly.size();
        for(size_t k=0;k<m;++k){
            auto A = poly[k];
            auto Bpt = poly[(k+1)%m];
            double fA = A.first*ux + A.second*uy - t;
            double fB = Bpt.first*ux + Bpt.second*uy - t;
            bool inA = fA <= eps;
            bool inB = fB <= eps;

            if(inA) newpoly.push_back(A);
            if(inA != inB){
                if(fabs(fA - fB) > denom_eps){
                    double pos = fA / (fA - fB);
                    double ix = A.first + (Bpt.first - A.first) * pos;
                    double iy = A.second + (Bpt.second - A.second) * pos;
                    newpoly.emplace_back(ix,iy);
                }
            }
        }
        if(newpoly.size()>=3) poly.swap(newpoly);
        // else keep old poly
    }
    return poly;
}

// 面積を計算
static double area_polygon(const vector<pair<double,double>>& poly)
{
    int m = poly.size();
    if(m<3) return 0;
    double area = 0;
    for(int i=0;i<m;++i){
        const auto& a = poly[i];
        const auto& b = poly[(i+1)%m];
        area += a.first*b.second - a.second*b.first;
    }
    return fabs(area)*0.5;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0;tc<T;++tc){
        int N;
        double B;
        cin>>N>>B;
        vector<pair<ll,ll>> sites(N);
        for(int i=0;i<N;++i){
            ll x,y;
            cin>>x>>y;
            sites[i]={x,y};
        }
        vector<double> areas;
        areas.reserve(N);
        for(int i=0;i<N;++i){
            auto cell = voronoi_cell(sites,i,B);
            double a = area_polygon(cell);
            areas.push_back(a);
        }
        double sum=0;
        for(double a:areas) sum+=a;
        double total = (2.0*B)*(2.0*B);
        // Output areas first
        cout<<fixed<<setprecision(9);
        for(double a:areas){
            cout<<a<<'\n';
        }
        // Then OK/BAD
        if(fabs(sum-total)<=1e-6) cout<<"OK\n";
        else cout<<"BAD\n";
    }
    return 0;
}
