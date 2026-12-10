#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/lucas.hpp"

// 出力: n <= 150 なら C(n, k) mod p、大きい n では C(n, k) = C(n-1, k-1) + C(n-1, k) を確かめて "ok"
int main() {
    int T;
    cin >> T;
    while (T--) {
        int p, q;
        cin >> p >> q;
        Lucas lu(p);
        while (q--) {
            ll n, k;
            cin >> n >> k;
            if (n <= 150) printf("%d\n", lu.C(n, k));
            else {
                if (lu.C(n, k) != (lu.C(n - 1, k - 1) + lu.C(n - 1, k)) % p) puts("BAD pascal");
                if (lu.C(n, k) != lu.C(n, n - k)) puts("BAD symmetry");
                puts("ok");
            }
        }
    }
}
