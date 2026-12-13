#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/durand-kerner.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    cout<<fixed<<setprecision(6);
    for(int tc=0; tc<T; ++tc){
        int d; 
        cin>>d;
        vector<double> coeff(d+1);
        for(int i=0;i<=d;i++) cin>>coeff[i];
        auto roots = poly_roots(coeff);
        if((int)roots.size()!=d){
            cout<<"BAD size\n";
            return 0;
        }
        // Ensure deterministic ordering (should be sorted by lib)
        sort(roots.begin(), roots.end(), [](const complex<double>&a,const complex<double>&b){
            if(fabs(a.real()-b.real())>1e-6) return a.real()<b.real();
            return a.imag()<b.imag();
        });
        for(int i=0;i<d;i++){
            double re = roots[i].real();
            double im = roots[i].imag();
            if(fabs(re)<5e-7) re=0.0;
            if(fabs(im)<5e-7) im=0.0;
            cout<<re<<" "<<im<<"\n";
        }
    }
    return 0;
}
