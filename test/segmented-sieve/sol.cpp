#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/segmented-sieve.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        long long L, R;
        cin >> L >> R;
        vector<long long> primes = primes_in_range(L, R);
        if(!primes.empty()){
            for(size_t i=0; i<primes.size(); ++i){
                if(i) cout << ' ';
                cout << primes[i];
            }
        }
        cout << '\n';
    }
    return 0;
}
