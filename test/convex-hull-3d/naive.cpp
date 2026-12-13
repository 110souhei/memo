// 3次元凸包を全三角形を列挙して判定するブートフォース実装
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using P3 = array<ll,3>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<P3> pts(N);
        for (int i = 0; i < N; ++i) cin >> pts[i][0] >> pts[i][1] >> pts[i][2];

        if (N < 4) {
            cout << 0 << "\n" << 0 << "\n";
            continue;
        }

        vector<array<int,3>> oriented;
        // enumerate all unordered triples
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                for (int k = j + 1; k < N; ++k) {
                    __int128 ux = (__int128)pts[j][0] - pts[i][0];
                    __int128 uy = (__int128)pts[j][1] - pts[i][1];
                    __int128 uz = (__int128)pts[j][2] - pts[i][2];
                    __int128 vx = (__int128)pts[k][0] - pts[i][0];
                    __int128 vy = (__int128)pts[k][1] - pts[i][1];
                    __int128 vz = (__int128)pts[k][2] - pts[i][2];
                    __int128 nx = uy * vz - uz * vy; // cross(u,v)
                    __int128 ny = uz * vx - ux * vz;
                    __int128 nz = ux * vy - uy * vx;
                    bool pos = false, neg = false;
                    for (int l = 0; l < N; ++l)
                        if (l != i && l != j && l != k) {
                            __int128 wx = (__int128)pts[l][0] - pts[i][0];
                            __int128 wy = (__int128)pts[l][1] - pts[i][1];
                            __int128 wz = (__int128)pts[l][2] - pts[i][2];
                            __int128 d = nx * wx + ny * wy + nz * wz;
                            if (d > 0) pos = true;
                            else if (d < 0) neg = true;
                            else { pos = neg = true; break; } // coplanar, not a face
                        }
                    if (pos && neg) continue; // not a hull face
                    if (pos && !neg)
                        oriented.push_back({i, k, j}); // reverse orientation
                    else
                        oriented.push_back({i, j, k}); // keep orientation
                }

        // compute volume sum
        __int128 volSum = 0;
        for (auto &f : oriented) {
            int a = f[0], b = f[1], c = f[2];
            __int128 ax = pts[a][0], ay = pts[a][1], az = pts[a][2];
            __int128 bx = pts[b][0], by = pts[b][1], bz = pts[b][2];
            __int128 cx = pts[c][0], cy = pts[c][1], cz = pts[c][2];
            __int128 cross_x = by * cz - bz * cy;
            __int128 cross_y = bz * cx - bx * cz;
            __int128 cross_z = bx * cy - by * cx;
            __int128 det = ax * cross_x + ay * cross_y + az * cross_z;
            volSum += det;
        }

        int F = (int)oriented.size();
        cout << F << "\n";
        cout << (ll)volSum << "\n";

        vector<array<int,3>> outFaces;
        outFaces.reserve(F);
        for (auto f : oriented) {
            array<int,3> sf = {f[0], f[1], f[2]};
            sort(sf.begin(), sf.end());
            outFaces.push_back(sf);
        }
        sort(outFaces.begin(), outFaces.end());
        for (auto &sf : outFaces)
            cout << sf[0] << " " << sf[1] << " " << sf[2] << "\n";
    }
    return 0;
}
