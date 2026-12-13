#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/matrix-exponential.hpp"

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
        vector<vector<double>> A(n, vector<double>(n));
        for(int i=0;i<n;++i)
            for(int j=0;j<n;++j)
                cin>>A[i][j];
        auto B = expm(A);
        cout<<"\n";
        for(int i=0;i<n;++i){
            for(int j=0;j<n;++j){
                cout<<B[i][j] << ' ';
            }
            cout<<"\n";
        }
    }
    return 0;
}
