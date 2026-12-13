// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   N              (凸多角形の頂点数 N)
//   N 行の "x y"  (凸多角形の頂点を CCW 順に列挙, 座標は整数)
//   ただし空行以外は存在しない。
//   big モードでは T=1、N=200000、座標は -10^6~10^6 の範囲で生成し、
//   各頂点は連続した角度で配置される (近似円形)。
//
// 答え: 各ケースに対し 2 行を 1 行ずつ出力する。
//   1 行目: polygon_width の値（小数点以下 9 桁）
//   2 行目: min_area_rectangle の値（小数点以下 9 桁）
//   例:
//   1.234567890
//   12.345678901
//

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

// ----------------- Convex hull (monotone chain) -----------------
vector<pii> convex_hull(vector<pii> pts){
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if(pts.size() <= 1) return pts;
    vector<pii> lower, upper;
    for(auto &p: pts){
        while(lower.size() >= 2){
            auto [x1,y1] = lower[lower.size()-2];
            auto [x2,y2] = lower[lower.size()-1];
            auto [x3,y3] = p;
            if( (x2-x1)*(y3-y1) - (y2-y1)*(x3-x1) <= 0 ) lower.pop_back();
            else break;
        }
        lower.push_back(p);
    }
    for(int i=(int)pts.size()-1;i>=0;--i){
        auto &p = pts[i];
        while(upper.size() >= 2){
            auto [x1,y1] = upper[upper.size()-2];
            auto [x2,y2] = upper[upper.size()-1];
            auto [x3,y3] = p;
            if( (x2-x1)*(y3-y1) - (y2-y1)*(x3-x1) <= 0 ) upper.pop_back();
            else break;
        }
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower; // CCW order
}

// ----------------- Small random polygon -----------------
vector<pii> random_polygon(mt19937_64 &rng, int degenerate_type){
    // degenerate_type: 0 normal, 1 single point, 2 large coord
    uniform_int_distribution<int> dist_small(-20, 20);
    uniform_int_distribution<int> dist_big((int)-1e9, (int)1e9);
    int n = rng() % 6 + 3; // 3..8 points
    vector<pii> pts;
    if(degenerate_type==1){
        pts.emplace_back(0,0);
        return pts;
    }
    for(int i=0;i<n;i++){
        if(degenerate_type==2){
            pts.emplace_back(dist_big(rng), dist_big(rng));
        }else{
            pts.emplace_back(dist_small(rng), dist_small(rng));
        }
    }
    return convex_hull(pts);
}

// ----------------- Big polygon -----------------
vector<pii> big_polygon(int N){
    const long double R = 1000000.0L;
    const long double PI = acosl(-1.0L);
    vector<pii> pts;
    pts.reserve(N);
    for(int i=0;i<N;i++){
        long double ang = 2.0L*PI * (long double)i / N;
        long double x = cosl(ang) * R;
        long double y = sinl(ang) * R;
        pts.emplace_back((ll)llround(x), (ll)llround(y));
    }
    return pts;
}

// ----------------- Main -----------------
int main(int argc, char**argv){
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc>2 && strcmp(argv[2],"big")==0);

    if(big){
        int N = 200000;
        cout << 1 << "\n\n";
        cout << N << "\n";
        vector<pii> poly = big_polygon(N);
        for(auto &p: poly) cout << p.first << " " << p.second << "\n";
        return 0;
    }

    uniform_int_distribution<int> dist_cases(20, 40); // 20-40 cases
    int T = dist_cases(rng);
    cout << T << "\n";
    for(int ti=0; ti<T; ti++){
        if(ti) cout << "\n";
        int type = rng() % 20;
        vector<pii> poly;
        if(type==0) poly = random_polygon(rng, 0);          // normal
        else if(type==1) poly = random_polygon(rng, 1);     // single point
        else if(type==2) poly = random_polygon(rng, 2);     // large coords
        else poly = random_polygon(rng, 0);                 // default

        cout << poly.size() << "\n";
        for(auto &p: poly) cout << p.first << " " << p.second << "\n";
    }
    return 0;
}
