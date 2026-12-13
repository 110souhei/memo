// 使い方: gen <seed> [big]
// 出力: 最初に T を出力し、各ケースの前に空行 1 行を入れる。
//   N                          (凸多角形の頂点数)
//   N 行の "x y"                (整数座標、頂点は反時計回り順)
//   M                          (切断ラインの数、1〜3)
//   M 行の "ax ay bx by"       (整数座標で定義する 2 点)
//
// big モードでは T=1、N=200000、M=3、座標は ±1e9 程度に設定され、
// できるだけ大きなケースを生成する。
//
// 答え: 各ケースに対し
//   行 1: 「残った多角形の面積」(9 桁の小数)
//   行 2: 面積 > 1e-9 なら「重心座標」(9 桁の小数、x と y を空白で区切る)
//   行 2 が不要な場合は作らない。
// 例えば
//   12.345678901
//   0.123456789 0.987654321
// のように出力する。
//
// 解法は、convexPolygonCut.hpp の関数群を呼び出して計算する。
// 実装は lib ではなく、この入力を用いて解を求める sol.cpp と naive.cpp を実装する。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

// ランダム数生成
inline ll uniform_ll(mt19937_64& rng, ll l, ll r){
    return uniform_int_distribution<ll>(l,r)(rng);
}
inline int uniform_int(mt19937_64& rng, int l, int r){
    return uniform_int_distribution<int>(l,r)(rng);
}

// 2 点の直線上で外積
inline ll cross_ll(const pii& a, const pii& b, const pii& c){
    return (b.first - a.first) * (c.second - a.second)
         - (b.second - a.second) * (c.first - a.first);
}

// Andrew monotone chain
vector<pii> convex_hull(vector<pii> pts){
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;
    vector<pii> H(pts.size() * 2);
    int k = 0;
    // lower hull
    for(auto p : pts){
        while(k >= 2 && cross_ll(H[k-2], H[k-1], p) <= 0) k--;
        H[k++] = p;
    }
    // upper hull
    for(int i = (int)pts.size()-2, t = k+1; i >= 0; i--){
        auto p = pts[i];
        while(k >= t && cross_ll(H[k-2], H[k-1], p) <= 0) k--;
        H[k++] = p;
    }
    H.resize(k-1);
    return H; // counter-clockwise, no collinear edges
}

// 大きな凸多角形を生成
vector<pii> big_polygon(int N){
    vector<pii> res;
    res.reserve(N);
    const double PI = acos(-1);
    for(int i=0;i<N;i++){
        double theta = 2*PI*i/N;
        double r = 1e6 + i; // slight variation
        ll x = ll(round(r * cos(theta)));
        ll y = ll(round(r * sin(theta)));
        res.emplace_back(x,y);
    }
    // ensure counter-clockwise: compute signed area
    ll area2 = 0;
    for(int i=0;i<N;i++){
        int j = (i+1)%N;
        area2 += res[i].first * res[j].second - res[j].first * res[i].second;
    }
    if(area2 < 0){
        reverse(res.begin(), res.end());
    }
    return res;
}

int main(int argc, char** argv){
    mt19937_64 rng( atoll(argv[1]) );
    bool big = (argc > 2 && string(argv[2]) == "big");

    int T;
    if(big){
        T = 1;
    }else{
        T = uniform_int(rng, 20, 50);
    }

    cout << T << "\n\n"; // T and first empty line

    for(int tc=0; tc<T; ++tc){
        // 1 empty line before case
        if(tc!=0) cout << "\n";
        vector<pii> poly;
        if(big){
            poly = big_polygon(200000);
        }else{
            int N = uniform_int(rng, 3, 8);
            while(true){
                vector<pii> pts;
                pts.reserve(N);
                for(int i=0;i<N;i++){
                    ll x = uniform_ll(rng, -10, 10);
                    ll y = uniform_ll(rng, -10, 10);
                    pts.emplace_back(x,y);
                }
                auto hull = convex_hull(pts);
                if(hull.size() >= 3){
                    poly = hull;
                    break;
                }
            }
        }
        int Np = poly.size();
        cout << Np << "\n";
        for(auto &p: poly){
            cout << p.first << " " << p.second << "\n";
        }
        int M;
        if(big){
            M = 3;
        }else{
            M = uniform_int(rng, 1, 3);
        }
        cout << M << "\n";
        for(int m=0; m<M; ++m){
            ll ax, ay, bx, by;
            while(true){
                ax = uniform_ll(rng, big? -2000000 : -10, big? 2000000 : 10);
                ay = uniform_ll(rng, big? -2000000 : -10, big? 2000000 : 10);
                bx = uniform_ll(rng, big? -2000000 : -10, big? 2000000 : 10);
                by = uniform_ll(rng, big? -2000000 : -10, big? 2000000 : 10);
                if(ax != bx || ay != by) break;
            }
            cout << ax << " " << ay << " " << bx << " " << by << "\n";
        }
    }
    return 0;
}
