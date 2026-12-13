#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/runge-kutta.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    cout.setf(ios::fixed);
    cout<<setprecision(9);
    for(int tc=0; tc<T; ++tc){
        int n;
        cin>>n;
        vector<vector<double>> M(n, vector<double>(n));
        for(int i=0;i<n;++i)
            for(int j=0;j<n;++j)
                cin>>M[i][j];
        vector<double> y0(n);
        for(int i=0;i<n;++i) cin>>y0[i];
        double t1;
        cin>>t1;
        auto f = [&](double /*t*/, const vector<double>& y){
            vector<double> z(n,0.0);
            for(int i=0;i<n;++i){
                double sum = 0;
                for(int j=0;j<n;++j) sum += M[i][j]*y[j];
                z[i] = sum;
            }
            return z;
        };
        vector<double> r4 = rk4(f, 0.0, y0, t1, 4000);
        for(int i=0;i<n;++i){
            cout<<r4[i];
            if(i+1<n) cout<<" ";
        }
        cout<<"\n";
        vector<double> r45 = rk45(f, 0.0, y0, t1);
        for(int i=0;i<n;++i){
            cout<<r45[i];
            if(i+1<n) cout<<" ";
        }
        cout<<"\n";
    }
    return 0;
}
