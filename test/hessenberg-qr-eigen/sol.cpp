#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/hessenberg-qr-eigen.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int n;
        cin >> n;
        vector<vector<double>> A(n, vector<double>(n));
        for(int i=0; i<n; ++i){
            for(int j=0; j<n; ++j){
                long long val;
                cin >> val;
                A[i][j] = static_cast<double>(val);
            }
        }
        vector< complex<double> > eigs = eigenvalues(A);
        // sort by real then imag with tolerance 1e-9
        const double eps=1e-9;
        sort(eigs.begin(), eigs.end(), [&](const complex<double>& a, const complex<double>& b){
            if(fabs(a.real()-b.real())>eps) return a.real()<b.real();
            return a.imag()<b.imag();
        });
        for(int i=0; i<n; ++i){
            double r=eigs[i].real(), im=eigs[i].imag();
            // zero out small imag parts as per spec
            if(fabs(im)<5e-10) im=0.0;
            printf("%.9f %.9f\n", r, im);
        }
    }
    return 0;
}
