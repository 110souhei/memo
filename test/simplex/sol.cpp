#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/simplex.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n,m;
        cin>>n>>m;
        vector<vector<double>> A(m, vector<double>(n));
        for(int i=0;i<m;i++)for(int j=0;j<n;j++)cin>>A[i][j];
        vector<double> b(m);
        for(int i=0;i<m;i++)cin>>b[i];
        vector<double> c(n);
        for(int j=0;j<n;j++)cin>>c[j];
        Simplex simplex(A,b,c);
        int st = simplex.solve();
        if(st==0){
            printf("0 %.6f\n", simplex.value);
        }else if(st==1){
            printf("1\n");
        }else{
            printf("2\n");
        }
    }
    return 0;
}
