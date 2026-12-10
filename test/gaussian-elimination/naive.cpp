// 行列式は置換の総和。ランクと解けるかは、全ての x について A x を列挙して像の大きさ (p^ランク) で調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int p, h, w;
        cin >> p >> h >> w;
        vector<vector<ll>> a(h, vector<ll>(w));
        vector<ll> b(h);
        for (auto& row : a) for (auto& x : row) cin >> x;
        for (auto& x : b) cin >> x;
        if (h == w) {
            vector<int> perm(h);
            iota(perm.begin(), perm.end(), 0);
            ll det = 0;
            do {
                int inv = 0;
                for (int i = 0; i < h; i++) for (int j = i + 1; j < h; j++) if (perm[i] > perm[j]) inv++;
                ll t = inv % 2 ? -1 : 1;
                for (int i = 0; i < h; i++) t *= a[i][perm[i]];
                det += t;
            } while (next_permutation(perm.begin(), perm.end()));
            printf("%lld %lld ", (det % p + p) % p, det);
        }
        set<vector<ll>> img;
        int total = 1;
        for (int i = 0; i < w; i++) total *= p;
        for (int m = 0; m < total; m++) {
            vector<ll> x(w);
            for (int j = 0, t = m; j < w; j++, t /= p) x[j] = t % p;
            vector<ll> y(h, 0);
            for (int i = 0; i < h; i++) {
                for (int j = 0; j < w; j++) y[i] += a[i][j] * x[j];
                y[i] %= p;
            }
            img.insert(y);
        }
        int r = 0;
        for (int s = img.size(); s > 1; s /= p) r++;
        printf("%d |", r);
        if (img.count(b)) printf(" yes %d\n", w - r);
        else printf(" no\n");
    }
}
