// 直球直径法で最適円を枚挙し、内部点数を直接数える
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const long double EPS = 1e-9L;
    const long double R_EPS = 1e-7L;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<pair<long double,long double>> pts(N);
        for (int i = 0; i < N; ++i) {
            long double x, y;
            cin >> x >> y;
            pts[i] = {x, y};
        }
        long double R;
        cin >> R;
        long double R2 = R * R;
        int best = 1;
        // centers at each point
        for (int i = 0; i < N; ++i) {
            long double cx = pts[i].first;
            long double cy = pts[i].second;
            int cnt = 0;
            for (int j = 0; j < N; ++j) {
                long double dx = cx - pts[j].first;
                long double dy = cy - pts[j].second;
                if (dx * dx + dy * dy <= R2 + R_EPS) ++cnt;
            }
            best = max(best, cnt);
        }
        // centers through each pair
        for (int i = 0; i < N; ++i) {
            for (int j = i + 1; j < N; ++j) {
                long double dx = pts[j].first - pts[i].first;
                long double dy = pts[j].second - pts[i].second;
                long double d2 = dx * dx + dy * dy;
                long double d = sqrt((long double)d2);
                if (d > 2 * R + EPS) continue;
                if (d < EPS) continue; // coincident points, already considered
                long double midx = (pts[i].first + pts[j].first) / 2.0L;
                long double midy = (pts[i].second + pts[j].second) / 2.0L;
                long double h = sqrt(max((long double)0.0L, R2 - (d / 2.0L) * (d / 2.0L)));
                // perpendicular unit vector
                long double ux = -dy / d;
                long double uy =  dx / d;
                // two centers
                for (int sign = -1; sign <= 1; sign += 2) {
                    long double cx = midx + sign * ux * h;
                    long double cy = midy + sign * uy * h;
                    int cnt = 0;
                    for (int k = 0; k < N; ++k) {
                        long double ddx = cx - pts[k].first;
                        long double ddy = cy - pts[k].second;
                        if (ddx * ddx + ddy * ddy <= R2 + R_EPS) ++cnt;
                    }
                    best = max(best, cnt);
                }
            }
        }
        cout << best << '\n';
    }
    return 0;
}
