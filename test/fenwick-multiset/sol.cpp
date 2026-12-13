#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/fenwick-multiset.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        FenwickMultiset fs(n);
        for (int i = 0; i < q; ++i) {
            int t;
            long long x;
            cin >> t >> x;
            if (t == 0) {
                fs.insert((int)x);
            } else if (t == 1) {
                fs.erase((int)x);
            } else if (t == 2) {
                printf("%lld\n", fs.count((int)x));
            } else if (t == 3) {
                printf("%lld\n", fs.rank((int)x));
            } else if (t == 4) {
                int res = fs.kth(x);
                printf("%lld\n", (long long)res);
            } else if (t == 5) {
                printf("%lld\n", fs.size());
            }
        }
    }
    return 0;
}
