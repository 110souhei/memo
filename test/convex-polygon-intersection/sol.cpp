#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-polygon-intersection.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int N,M;
        cin >> N >> M;
        vector<pair<double,double>> P(N), Q(M);
        for(int i=0;i<N;++i){
            ll x,y; cin >> x >> y;
            P[i]={double(x), double(y)};
        }
        for(int i=0;i<M;++i){
            ll x,y; cin >> x >> y;
            Q[i]={double(x), double(y)};
        }
        double area = convex_intersection_area(P,Q);
        printf("%.9f\n", area);
    }
    return 0;
}
