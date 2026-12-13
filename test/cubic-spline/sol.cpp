#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/cubic-spline.hpp"

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=0; tc<T; ++tc){
        int N,Q;
        scanf("%d%d",&N,&Q);
        vector<double> xs(N), ys(N);
        for(int i=0;i<N;i++){
            int xi; scanf("%d",&xi); xs[i]=xi;
        }
        for(int i=0;i<N;i++){
            int yi; scanf("%d",&yi); ys[i]=yi;
        }
        CubicSpline spline(xs,ys);
        for(int i=0;i<Q;i++){
            double t; scanf("%lf",&t);
            double val = spline(t);
            double der = spline.derivative(t);
            printf("%.9f %.9f\n", val, der);
        }
    }
    return 0;
}
