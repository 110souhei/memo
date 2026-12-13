#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/bicgstab.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int n, m;
        cin >> n >> m;
        vector<tuple<int,int,double>> triplets;
        triplets.reserve(m);
        for(int i=0;i<m;i++){
            int r,c,v;
            cin>>r>>c>>v;
            triplets.emplace_back(r,c,(double)v);
        }
        vector<double> b(n);
        for(int i=0;i<n;i++){
            int bi; cin>>bi; b[i] = bi;
        }
        SparseMatrix A = SparseMatrix::from_triplets(n, triplets);
        vector<double> x = bicgstab(A, b);
        for(int i=0;i<n;i++){
            if(i) printf(" ");
            printf("%.9f", x[i]);
        }
        printf("\n");
    }
    return 0;
}
