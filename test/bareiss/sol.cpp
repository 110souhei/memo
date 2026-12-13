#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/bareiss.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while(T--){
        int op;
        cin >> op;
        if(op == 0){
            int n; cin >> n;
            vector<vector<long long>> a(n, vector<long long>(n));
            for(int i = 0; i < n; ++i){
                for(int j = 0; j < n; ++j){
                    cin >> a[i][j];
                }
            }
            long long ans = bareiss_det(a);
            printf("%lld\n", ans);
        }else{
            int n, m; cin >> n >> m;
            vector<vector<long long>> a(n, vector<long long>(m));
            for(int i = 0; i < n; ++i){
                for(int j = 0; j < m; ++j){
                    cin >> a[i][j];
                }
            }
            int ans = bareiss_rank(a);
            printf("%d\n", ans);
        }
    }
    return 0;
}
