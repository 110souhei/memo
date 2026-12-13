// 使い方: gen <seed> [big]
// 出力: T / それぞれのケースの前に1行空行（cinはスキップ）: N / N行 "x y" …  
// ただし空行以外は存在しない。bigモードなら T=1, N=3000, x, y ∈ [-1000000, 1000000] をランダムに生成。  
//
// 答え: それぞれのケースに対し、
// Delaunay::delaunay が返す三角形リストを1行ずつ "a b c" として出力する。  
// 三角形内の頂点番号は昇順で、全体の並びもソート済みである。  
// 例:
// 0 1 2
// 0 2 3
// ...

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

bool valid(const vector<pii>& pts){
    int n = pts.size();
    // No three collinear
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            for(int k=j+1;k<n;k++)
                if(cross(pts[i], pts[j], pts[k]) == 0) return false;
    // No four cocircular
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            for(int k=j+1;k<n;k++)
                for(int l=k+1;l<n;l++)
                    if(incircle_det(pts[i], pts[j], pts[k], pts[l]) == 0)
                        return false;
    return true;
}

int main(int argc, char**argv){
    mt19937_64 rng(atoll(argv[1]));
    bool big = false;
    if(argc > 2 && string(argv[2]) == "big") big = true;

    vector<vector<pii>> cases;
    if(big){
        const int N = 3000;
        vector<pii> pts;
        pts.reserve(N);
        unordered_set<long long> used;
        while((int)pts.size() < N){
            ll x = uniform_int_distribution<ll>(-1'000'000, 1'000'000)(rng);
            ll y = uniform_int_distribution<ll>(-1'000'000, 1'000'000)(rng);
            long long key = ((x + 1'000'000LL) << 20) ^ (y + 1'000'000LL);
            if(used.insert(key).second) pts.emplace_back(x, y);
        }
        cases.push_back(std::move(pts));
    }else{
        int T = uniform_int_distribution<int>(20, 50)(rng);
        for(int t=0;t<T;t++){
            int N = uniform_int_distribution<int>(1, 8)(rng);
            vector<pii> pts;
            while(true){
                pts.clear();
                unordered_set<long long> used;
                while((int)pts.size() < N){
                    ll x = uniform_int_distribution<ll>(-30, 30)(rng);
                    ll y = uniform_int_distribution<ll>(-30, 30)(rng);
                    long long key = ((x + 30) << 6) | (y + 30);
                    if(used.insert(key).second) pts.emplace_back(x, y);
                }
                if(valid(pts)) break;
            }
            cases.push_back(std::move(pts));
        }
    }

    cout << cases.size() << "\n";
    for(const auto& pts : cases){
        cout << "\n";
        cout << pts.size() << "\n";
        for(const auto& p : pts){
            cout << p.first << " " << p.second << "\n";
        }
    }
    return 0;
}
