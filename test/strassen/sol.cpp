#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/strassen.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int n,m,k,cutoff;
        cin>>n>>m>>k>>cutoff;
        vector<vector<ll>> A(n, vector<ll>(m));
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++) cin>>A[i][j];
        }
        vector<vector<ll>> B(m, vector<ll>(k));
        for(int i=0;i<m;i++){
            for(int j=0;j<k;j++) cin>>B[i][j];
        }
        auto C = strassen(A,B,cutoff);
        for(int i=0;i<n;i++){
            for(int j=0;j<k;j++){
                cout<<C[i][j];
                if(j+1<k) cout<<' ';
            }
            cout<<"\n";
        }
        if(tc+1<T) cout<<"\n";
    }
    return 0;
}
