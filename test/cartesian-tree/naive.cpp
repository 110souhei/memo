// 定義どおり、区間の最小値 (同じ値なら左端) を根にして左右を再帰的に作る
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
vector<ll> a;
vector<int> par, lc, rc, L, R;

int build(int l, int r, int p, bool mx) {
    if (l >= r) return -1;
    int m = l;
    for (int i = l; i < r; i++) if (mx ? a[i] > a[m] : a[i] < a[m]) m = i;
    par[m] = p, L[m] = l, R[m] = r;
    lc[m] = build(l, m, m, mx);
    rc[m] = build(m + 1, r, m, mx);
    return m;
}

int main() {
    cin >> n;
    a.resize(n);
    for (auto& x : a) cin >> x;
    for (bool mx : {false, true}) {
        par.assign(n, -1), lc.assign(n, -1), rc.assign(n, -1), L.assign(n, 0), R.assign(n, 0);
        printf("%d\n", build(0, n, -1, mx));
        for (auto* v : {&par, &lc, &rc, &L, &R}) {
            for (int x : *v) printf("%d ", x);
            printf("\n");
        }
    }
}
