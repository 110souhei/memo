// test/circle-union-area/naive.cpp
// 愚直解: 円の左右端と 2 円の交点の x で縦に区切り、各区間の中央で弦の和集合を作る。
// 区間の中では弦の端を与える円弧が変わらないので、その円弧を不定積分で厳密に積分する。
#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

struct C { ld x, y, r; };

// sqrt(r^2 - (t - c)^2) の不定積分
ld F(ld t, ld c, ld r) {
    ld u = max((ld)-1, min((ld)1, (t - c) / r));
    return (r * u * r * sqrtl(max((ld)0, 1 - u * u)) + r * r * asinl(u)) / 2;
}

ld union_area(const vector<C>& cs) {
    vector<ld> xs;
    int n = cs.size();
    for (int i = 0; i < n; i++) {
        xs.push_back(cs[i].x - cs[i].r);
        xs.push_back(cs[i].x + cs[i].r);
        for (int j = i + 1; j < n; j++) {
            ld dx = cs[j].x - cs[i].x, dy = cs[j].y - cs[i].y, d = sqrtl(dx * dx + dy * dy);
            if (d < 1e-18 || d > cs[i].r + cs[j].r || d < fabsl(cs[i].r - cs[j].r)) continue;
            ld a = (cs[i].r * cs[i].r - cs[j].r * cs[j].r + d * d) / (2 * d);
            ld h = sqrtl(max((ld)0, cs[i].r * cs[i].r - a * a));
            ld mx = cs[i].x + a * dx / d;
            xs.push_back(mx + h * dy / d);
            xs.push_back(mx - h * dy / d);
        }
    }
    sort(xs.begin(), xs.end());
    ld total = 0;
    for (size_t k = 0; k + 1 < xs.size(); k++) {
        ld x1 = xs[k], x2 = xs[k + 1];
        if (x2 - x1 < 1e-15) continue;
        ld xm = (x1 + x2) / 2;
        // (下端, 上端, 下端の円, 上端の円)
        vector<tuple<ld, ld, int, int>> iv;
        for (int i = 0; i < n; i++) {
            ld t = xm - cs[i].x;
            if (fabsl(t) >= cs[i].r) continue;
            ld h = sqrtl(cs[i].r * cs[i].r - t * t);
            iv.emplace_back(cs[i].y - h, cs[i].y + h, i, i);
        }
        sort(iv.begin(), iv.end());
        auto add = [&](int lo, int hi) {   // 円 hi の上側の弧 - 円 lo の下側の弧 を [x1, x2] で積分
            const C &a = cs[lo], &b = cs[hi];
            ld up = b.y * (x2 - x1) + F(x2, b.x, b.r) - F(x1, b.x, b.r);
            ld dn = a.y * (x2 - x1) - (F(x2, a.x, a.r) - F(x1, a.x, a.r));
            total += up - dn;
        };
        for (size_t s = 0; s < iv.size();) {
            auto [lo, hi, li, hiIdx] = iv[s];
            size_t t = s + 1;
            while (t < iv.size() && get<0>(iv[t]) <= hi) {
                if (get<1>(iv[t]) > hi) { hi = get<1>(iv[t]); hiIdx = get<3>(iv[t]); }
                t++;
            }
            add(li, hiIdx);
            s = t;
        }
    }
    return total;
}

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<C> cs(N);
        for (auto& c : cs) {
            long long x, y, r;
            cin >> x >> y >> r;
            c = {(ld)x, (ld)y, (ld)r};
        }
        printf("%.9Lf\n", union_area(cs));
        if (N >= 2) {
            const ld PI = acosl(-1);
            ld inter = PI * cs[0].r * cs[0].r + PI * cs[1].r * cs[1].r - union_area({cs[0], cs[1]});
            printf("%.9Lf\n", max((ld)0, inter));
        }
    }
    return 0;
}
