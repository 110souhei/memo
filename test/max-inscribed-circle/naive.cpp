// Brute force: check all triples of edges and solve for the
// circle that is tangent to the three edges.  This is only
// used for small test cases; for large polygons the library is used.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static long double det3(long double a00,long double a01,long double a02,
                       long double a10,long double a11,long double a12,
                       long double a20,long double a21,long double a22){
    return a00*(a11*a22 - a12*a21)
         - a01*(a10*a22 - a12*a20)
         + a02*(a10*a21 - a11*a20);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    cout<<fixed<<setprecision(9);
    for(int tc=0; tc<T; ++tc){
        int n; cin>>n;
        vector<pair<ll,ll>> P(n);
        for(int i=0;i<n;++i) cin>>P[i].first>>P[i].second;
        // precompute for each edge i: a_i, b_i, len_i, cross_i
        vector<double> a(n), b(n), len(n), cross(n);
        for(int i=0;i<n;++i){
            int j=(i+1)%n;
            ll xi=P[i].first, yi=P[i].second;
            ll xj=P[j].first, yj=P[j].second;
            double dx = double(xj-xi), dy = double(yj-yi);
            a[i] = -dy;
            b[i] =  dx;
            len[i] = hypot(dx,dy);
            cross[i] = dx*yi - dy*xi;      // = a_i*xi + b_i*yi
        }
        double best = 0.0;
        const double EPS = 1e-9;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                for(int k=j+1;k<n;k++){
                    double det = det3(a[i],b[i],-len[i],
                                      a[j],b[j],-len[j],
                                      a[k],b[k],-len[k]);
                    if(fabsl(det) < 1e-12) continue; // degenerate
                    double detX = det3(cross[i],b[i],-len[i],
                                         cross[j],b[j],-len[j],
                                         cross[k],b[k],-len[k]);
                    double detY = det3(a[i],cross[i],-len[i],
                                         a[j],cross[j],-len[j],
                                         a[k],cross[k],-len[k]);
                    double detR = det3(a[i],b[i],cross[i],
                                         a[j],b[j],cross[j],
                                         a[k],b[k],cross[k]);
                    double X = detX/det;
                    double Y = detY/det;
                    double r = detR/det;
                    if(r < -EPS) continue;
                    bool ok = true;
                    for(int e=0;e<n && ok;e++){
                        double signedDist = (a[e]*X + b[e]*Y - cross[e]) / len[e];
                        if(signedDist < r - EPS) ok = false;
                    }
                    if(ok && r > best) best = r;
                }
            }
        }
        cout<<best<<"\n";
    }
    return 0;
}
