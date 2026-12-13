#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i= 0; i < (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/linear-sieve.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while(T--){
        int n;
        if (!(cin >> n)) break;
        LinearSieve ls(n);
        int q;
        if(!(cin >> q)){
            // big mode: no q, treat as 0
            q = 0;
            cin.clear();
        }
        rep(i,q){
            int x;
            cin >> x;
            auto fac = ls.factorize(x);
            if(fac.empty()){
                printf("0\n");
            }else{
                printf("%d", (int)fac.size());
                for(auto [p,e] : fac){
                    printf(" %d %d", p, e);
                }
                printf("\n");
            }
        }
    }
    return 0;
}
