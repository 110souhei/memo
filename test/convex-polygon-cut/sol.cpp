#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-polygon-cut.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int N;
        cin >> N;
        vector<convexPolygonCut::Pt> poly;
        poly.reserve(N);
        for(int i=0;i<N;i++){
            ll x,y;
            cin >> x >> y;
            poly.emplace_back((double)x, (double)y);
        }
        int M;
        cin >> M;
        for(int m=0;m<M;m++){
            ll ax,ay,bx,by;
            cin >> ax >> ay >> bx >> by;
            convexPolygonCut::Pt a{(double)ax, (double)ay};
            convexPolygonCut::Pt b{(double)bx, (double)by};
            poly = convex_cut(poly, a, b);
        }
        double area = polygon_area(poly);
        printf("%.9f\n", area);
        if(area > 1e-9){
            auto cen = polygon_centroid(poly);
            printf("%.9f %.9f\n", cen.first, cen.second);
        }
    }
    return 0;
}
