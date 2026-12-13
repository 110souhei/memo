#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/circle-polygon-intersection.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        ll cx, cy, r;
        int n;
        cin >> cx >> cy >> r >> n;
        vector<pair<double,double>> P(n);
        for(int i=0;i<n;++i){
            ll x,y; cin >> x >> y;
            P[i] = {double(x), double(y)};
        }
        double area = circle_polygon_area({double(cx), double(cy)}, double(r), P);
        printf("%.9f\n", area);
    }
    return 0;
}
