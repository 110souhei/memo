#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/merge-sort-tree.hpp"

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    MergeSortTree<ll> mst(a);
    int q;
    cin >> q;
    while (q--) {
        int t, l, r;
        ll x;
        cin >> t >> l >> r >> x;
        if (t == 1) printf("%d\n", mst.count_less(l, r, x));
        if (t == 2) printf("%d\n", mst.count_less_equal(l, r, x));
        if (t == 3) {
            ll hi;
            cin >> hi;
            printf("%d\n", mst.count_range(l, r, x, hi));
        }
        if (t == 4) printf("%lld\n", mst.sum_less(l, r, x));
        if (t == 5) printf("%lld\n", mst.kth(l, r, (int)x));
    }
}
