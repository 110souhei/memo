#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/svd-jacobi.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    const double tol = 1e-6;
    for(int tc=0; tc<T; ++tc){
        int m,n;
        // Skip optional blank line (cin >> handles whitespace)
        cin >> m >> n;
        vector<vector<double>> A(m, vector<double>(n));
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                cin >> A[i][j];
            }
        }
        SVD out = svd(A);
        // output singular values
        cout<<fixed<<setprecision(9);
        for(int i=0;i<n;i++){
            if(i) cout<<' ';
            cout<<out.S[i];
        }
        cout<<"\n";
        bool ok = true;
        // U^T U check
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                double dot = 0.0;
                for(int k=0;k<m;k++) dot += out.U[k][i] * out.U[k][j];
                double expect = (i==j)?1.0:0.0;
                if(fabs(dot-expect)>tol) { ok=false; break;}
            }
            if(!ok) break;
        }
        // V^T V check
        if(ok){
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++){
                    double dot = 0.0;
                    for(int k=0;k<n;k++) dot += out.V[k][i] * out.V[k][j];
                    double expect = (i==j)?1.0:0.0;
                    if(fabs(dot-expect)>tol) { ok=false; break;}
                }
                if(!ok) break;
            }
        }
        // Reconstruction check U*Σ*V^T
        if(ok){
            for(int i=0;i<m && ok;i++){
                for(int j=0;j<n;j++){
                    double val = 0.0;
                    for(int k=0;k<n;k++){
                        val += out.U[i][k] * out.S[k] * out.V[j][k];
                    }
                    if(fabs(val - A[i][j])>tol){ ok=false; break;}
                }
            }
        }
        cout<<(ok?1:0)<<"\n";
    }
    return 0;
}
