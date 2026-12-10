#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    int q;
    cin >> q;
    while (q--) {
        int t;
        cin >> t;
        bool ok;
        if (t == 1) {
            int i, j;
            cin >> i >> j;
            ok = set<ll>(a.begin(), a.begin() + i) == set<ll>(b.begin(), b.begin() + j);
        } else {
            int l1, r1, l2, r2;
            cin >> l1 >> r1 >> l2 >> r2;
            multiset<ll> x(a.begin() + l1, a.begin() + r1), y(b.begin() + l2, b.begin() + r2);
            ok = x == y;
        }
        puts(ok ? "Yes" : "No");
    }
}
