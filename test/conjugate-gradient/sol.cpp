#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/conjugate-gradient.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while(T--){
        // blank line before each case will be skipped by >> 
        int n;
        long long k;
        cin >> n >> k;
        vector<tuple<int,int,double>> entries;
        entries.reserve(k);
        for(long long ii=0; ii<k; ++ii){
            int i,j;
            double v;
            cin >> i >> j >> v;
            entries.emplace_back(i,j,v);
        }
        vector<double> b(n);
        for(int i=0;i<n;i++) cin >> b[i];
        vector<double> x = conjugate_gradient(n, entries, b);
        if(n==0){
            cout << '\n';
            continue;
        }
        cout.setf(ios::fixed); cout<<setprecision(9);
        for(int i=0;i<n;i++){
            if(i) cout << ' ';
            cout << x[i];
        }
        cout << '\n';
    }
    return 0;
}
