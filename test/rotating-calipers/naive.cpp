// test/rotating-calipers/naive.cpp
// 直線と角度ごとの投影で凸多角形の幅と最小矩形面積を総当たりで求める
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin >> T)) return 0;
    for(int tc = 0; tc < T; ++tc) {
        int N; 
        cin >> N;
        vector<pair<ll,ll>> P(N);
        for(int i = 0; i < N; ++i) {
            cin >> P[i].first >> P[i].second;
        }
        long double width_min = 0.0, area_min = 0.0;
        if(N < 2) {
            width_min = area_min = 0.0;
        } else {
            width_min = area_min = 1e100L;
            int n = N;
            for(int i = 0; i < n; ++i) {
                ll x1 = P[i].first, y1 = P[i].second;
                ll x2 = P[(i+1)%n].first, y2 = P[(i+1)%n].second;
                long double dx = (long double)x2 - x1;
                long double dy = (long double)y2 - y1;
                long double len = hypot(dx, dy);
                // normal vector (perpendicular to edge)
                long double nx = -dy, ny = dx;
                long double minN = 1e100L, maxN = -1e100L;
                long double minD = 1e100L, maxD = -1e100L;
                for(int j = 0; j < n; ++j) {
                    long double dotN = nx * P[j].first + ny * P[j].second;
                    if(dotN < minN) minN = dotN;
                    if(dotN > maxN) maxN = dotN;
                    long double dotD = dx * P[j].first + dy * P[j].second;
                    if(dotD < minD) minD = dotD;
                    if(dotD > maxD) maxD = dotD;
                }
                long double width = maxN - minN; // unnormalised
                long double height = maxD - minD; // unnormalised
                // scale to unit vectors
                width /= len;
                height /= len;
                long double area = width * height;
                if(width < width_min) width_min = width;
                if(area  < area_min ) area_min  = area;
            }
        }
        cout << fixed << setprecision(9) << (double)width_min << "\n"
             << (double)area_min << "\n";
    }
    return 0;
}
