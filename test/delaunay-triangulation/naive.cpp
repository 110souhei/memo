// ブルートフォースでデライオン三角形を全部列挙するプログラム
// 生成された入力を読み込み、同じ形式で三角形リストを出力する

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

__int128 cross(const pii& a, const pii& b, const pii& c){
    return (__int128)(b.first - a.first) * (c.second - a.second)
         - (__int128)(b.second - a.second) * (c.first - a.first);
}

__int128 incircle_det(const pii& a, const pii& b, const pii& c, const pii& p){
    auto A = a, B = b, C = c;
    __int128 cr = cross(A,B,C);
    if(cr < 0) swap(B, C);                 // make CCW
    __int128 ax = A.first - p.first;
    __int128 ay = A.second - p.second;
    __int128 bx = B.first - p.first;
    __int128 by = B.second - p.second;
    __int128 cx = C.first - p.first;
    __int128 cy = C.second - p.second;
    __int128 a_sq = ax*ax + ay*ay;
    __int128 b_sq = bx*bx + by*by;
    __int128 c_sq = cx*cx + cy*cy;
    __int128 det =
          ax * (by * c_sq - cy * b_sq)
        - ay * (bx * c_sq - cx * b_sq)
        + a_sq * (bx * cy - cx * by);
    return det;   // zero iff cocircular
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int tc = 0; tc < T; ++tc){
        int N;
        cin >> N;
        vector<pii> pts(N);
        for(int i = 0; i < N; ++i) cin >> pts[i].first >> pts[i].second;

        vector<array<int,3>> res;
        for(int i = 0; i < N; ++i)
            for(int j = i+1; j < N; ++j)
                for(int k = j+1; k < N; ++k){
                    if(cross(pts[i], pts[j], pts[k]) == 0) continue; // collinear
                    bool ok = true;
                    for(int l = 0; l < N; ++l){
                        if(l==i||l==j||l==k) continue;
                        if(incircle_det(pts[i], pts[j], pts[k], pts[l]) > 0){
                            ok = false; break;
                        }
                    }
                    if(ok) res.push_back({i,j,k});
                }
        sort(res.begin(), res.end());
        for(const auto& a : res)
            cout << a[0] << ' ' << a[1] << ' ' << a[2] << '\n';
    }
    return 0;
}
