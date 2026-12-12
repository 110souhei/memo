#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/minimum-enclosing-circle.hpp"

// 出力: 各点が円周上にあるかの 0/1 文字列。
// x, y, r と id は誤差があったり一意でなかったりするので、出力せずにここで確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<ll, ll>> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        MinimumEnclosingCircle c(p);
        const double eps = 1e-9;
        auto dist = [&](int i) { return hypot(p[i].first - c.x, p[i].second - c.y); };
        auto near = [&](double a, double b) { return abs(a - b) <= eps * max(a, b); };
        string s;
        for (int i = 0; i < n; i++) {
            int t = c.side(p[i]);
            if (t > 0) puts("BAD side");
            if (dist(i) > c.r * (1 + eps)) puts("BAD outside");
            if (t == 0 && !near(dist(i), c.r)) puts("BAD boundary");
            s += t == 0 ? '1' : '0';
        }
        // id は円周上の異なる点で、1 点なら半径 0、2 点なら直径の両端 (3 点なら円は 1 つに決まる)
        int m = c.id.size();
        if (m < 1 || m > 3) puts("BAD size");
        for (int i = 0; i < m; i++) {
            if (c.id[i] < 0 || c.id[i] >= n) puts("BAD id");
            else if (c.side(p[c.id[i]]) != 0) puts("BAD id");
            for (int j = 0; j < i; j++) {
                if (p[c.id[i]] == p[c.id[j]]) puts("BAD same");
            }
        }
        if (m == 1 && c.r != 0) puts("BAD radius");
        if (m == 2) {
            auto [ax, ay] = p[c.id[0]];
            auto [bx, by] = p[c.id[1]];
            if (!near(hypot(ax - bx, ay - by) / 2, c.r)) puts("BAD radius");
        }
        puts(s.c_str());
    }
}
