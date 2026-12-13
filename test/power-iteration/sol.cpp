#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/power-iteration.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout<<setprecision(9);
    while(T--){
        int op, n;
        double mu = 0.0;
        cin >> op >> n;
        if(op==2) cin >> mu;
        vector<vector<double>> A(n, vector<double>(n));
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) cin >> A[i][j];
        pair<double, vector<double>> res;
        if(op==1){
            res = power_iteration(A);
        }else{
            res = inverse_iteration(A, mu);
        }
        double lambda = res.first;
        const vector<double>& vec = res.second;
        cout << lambda;
        if(n>0){
            for(double v: vec){
                cout << " " << v;
            }
        }
        cout << "\n";
    }
    return 0;
}
