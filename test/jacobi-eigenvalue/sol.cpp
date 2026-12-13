#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/jacobi-eigenvalue.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while(T--){
        int n;
        cin >> n;
        vector<vector<double>> A(n, vector<double>(n));
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) cin >> A[i][j];
        auto res = jacobi_eigen(A);
        auto &vals = res.first;
        auto &vecs = res.second;
        for(int i=0;i<n;i++){
            if(i) printf(" ");
            printf("%.9f", vals[i]);
        }
        printf("\n");
        int ok = 1;
        if(n>0){
            for(int i=0;i<n;i++){
                double lambda = vals[i];
                auto &vec = vecs[i];
                double max_res = 0;
                for(int r=0;r<n;r++){
                    double prod = 0;
                    for(int k=0;k<n;k++) prod += A[r][k] * vec[k];
                    double diff = fabs(prod - lambda * vec[r]);
                    if(diff > max_res) max_res = diff;
                }
                if(max_res >= 1e-6){ ok = 0; break; }
                for(int j=i+1;j<n && ok;j++){
                    double dot = 0;
                    for(int k=0;k<n;k++) dot += vec[k] * vecs[j][k];
                    if(fabs(dot) >= 1e-6){ ok = 0; break; }
                }
                if(!ok) break;
            }
        }else{
            ok = 1;
        }
        printf("%d\n", ok);
    }
    return 0;
}
