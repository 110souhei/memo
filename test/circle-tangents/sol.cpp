#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/circle-tangents.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout << setprecision(6);
    while (T--) {
        int op;
        cin >> op;
        if (op == 1) {
            double px, py, cx, cy, r;
            cin >> px >> py;
            cin >> cx >> cy >> r;
            auto pts = tangent_points({px, py}, {cx, cy, r});
            sort(pts.begin(), pts.end(), [](const pair<double,double>& a,
                                            const pair<double,double>& b) {
                if (a.first < b.first - 1e-9) return true;
                if (b.first < a.first - 1e-9) return false;
                return a.second < b.second;
            });
            cout << pts.size() << "\n";
            for (auto &p : pts) {
                cout << p.first << " " << p.second << "\n";
            }
        } else if (op == 2) {
            double cx1, cy1, r1, cx2, cy2, r2;
            cin >> cx1 >> cy1 >> r1;
            cin >> cx2 >> cy2 >> r2;
            Circle a{cx1, cy1, r1};
            Circle b{cx2, cy2, r2};
            auto pts = circle_intersection(a, b);
            sort(pts.begin(), pts.end(), [](const pair<double,double>& a,
                                            const pair<double,double>& b) {
                if (a.first < b.first - 1e-9) return true;
                if (b.first < a.first - 1e-9) return false;
                return a.second < b.second;
            });
            cout << pts.size() << "\n";
            for (auto &p : pts) {
                cout << p.first << " " << p.second << "\n";
            }
        } else if (op == 3) {
            double cx1, cy1, r1, cx2, cy2, r2;
            cin >> cx1 >> cy1 >> r1;
            cin >> cx2 >> cy2 >> r2;
            Circle a{cx1, cy1, r1};
            Circle b{cx2, cy2, r2};
            auto tans = common_tangents(a, b);
            // Sort by first point
            sort(tans.begin(), tans.end(), [](const pair<pair<double,double>,pair<double,double>>& x,
                                              const pair<pair<double,double>,pair<double,double>>& y) {
                const auto &p1 = x.first, &p2 = y.first;
                if (p1.first < p2.first - 1e-9) return true;
                if (p2.first < p1.first - 1e-9) return false;
                if (p1.second < p2.second - 1e-9) return true;
                if (p2.second < p1.second - 1e-9) return false;
                return false;
            });
            cout << tans.size() << "\n";
            for (auto &tr : tans) {
                cout << tr.first.first << " " << tr.first.second << " "
                     << tr.second.first << " " << tr.second.second << "\n";
            }
        }
    }
    return 0;
}
