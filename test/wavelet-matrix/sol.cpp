#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/wavelet-matrix.hpp"

// kth_smallest, kth_largest, range_freq, prev_value(lo), next_value(lo)。値がなければ N
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    WaveletMatrix<ll> wm(a);
    auto out = [](optional<ll> v) {
        if (v) printf(" %lld", *v);
        else printf(" N");
    };
    while (q--) {
        int l, r, k;
        ll lo, hi;
        cin >> l >> r >> k >> lo >> hi;
        k %= r - l;
        printf("%lld %lld %d", wm.kth_smallest(l, r, k), wm.kth_largest(l, r, k), wm.range_freq(l, r, lo, hi));
        out(wm.prev_value(l, r, lo));
        out(wm.next_value(l, r, lo));
        printf("\n");
    }
}
