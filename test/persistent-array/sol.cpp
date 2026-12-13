#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/persistent-array.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        PersistentArray<long long> arr(a);          // version 0 already exists
        for (int i = 0; i < q; ++i) {
            int type;
            cin >> type;
            if (type == 1) {                       // set
                int v, idx;
                long long x;
                cin >> v >> idx >> x;
                int newV = arr.set(v, idx, x);     // new version id; we don't need to store it
                (void)newV; // unused, just to silence warnings
            } else {                               // get
                int v, idx;
                cin >> v >> idx;
                long long val = arr.get(v, idx);
                printf("%lld\n", val);
            }
        }
    }
    return 0;
}
