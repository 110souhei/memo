// 使い方: gen <seed> [big]
// 出力: T
//   各ケースには空行が1行含まれ、次の形式に従う:
//     N                (polygon の頂点数)
//     N 行の "x y"    (x, y は整数、-30 ≦ x, y ≦ 30、N ≤ 12)
//   big モードでは T=1、N=3000、座標は -1e9 ≦ x, y ≦ 1e9 の範囲で生成する
//
// 答え: 各ケースで 3 つの整数を空白で区切って 1 行に出力する:
//     <triangles> <area2> <flag>
//   triangles    : ear_clipping の結果得られる三角形の数 (N-2 か 0)
//   area2        : 多角形の面積の2倍の絶対値 (shoelace で計算)
//   flag         : すべての三角形が正の面積を持ち、かつ図形の頂点がいずれの三角形の内部にも入らないなら 1、そうでなければ 0
//   （実装側はこの出力を検証すること）
//
// 例 (小さいケース):
//   2
//
//   3
//   0 0
//   1 0
//   0 1
//
//   1
//   10 10
//
//   2 1 1
//   0 0 0

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

// ----------------- 角度・座標生成 -----------------
static const double TWO_PI = acos(-1.0)*2.0;
static mt19937_64 rng;

ll rnd_ll(ll a, ll b){ // [a, b]
    return uniform_int_distribution<ll>(a, b)(rng);
}
int rnd_int(int a, int b){ // [a, b]
    return uniform_int_distribution<int>(a, b)(rng);
}

// orientation: >0 ccw, <0 cw, 0 collinear
static inline ll orient(const pii &a, const pii &b, const pii &c){
    return (b.first - a.first)*(c.second - a.second) - (b.second - a.second)*(c.first - a.first);
}

// check if segments p1p2 and q1q2 intersect (including touch)
bool seg_intersect(const pii &p1, const pii &p2, const pii &q1, const pii &q2){
    ll o1 = orient(p1,p2,q1);
    ll o2 = orient(p1,p2,q2);
    ll o3 = orient(q1,q2,p1);
    ll o4 = orient(q1,q2,p2);
    if(o1==0 && o2==0 && o3==0 && o4==0){
        // collinear - check overlapping segments
        auto on = [](ll a, ll b, ll c){ return min(a,b) <= c && c <= max(a,b); };
        return on(p1.first,p2.first,q1.first) && on(p1.second,p2.second,q1.second) ||
               on(p1.first,p2.first,q2.first) && on(p1.second,p2.second,q2.second);
    }
    return ( (o1>0) != (o2>0) ) && ( (o3>0) != (o4>0) );
}

// generate simple convex polygon with N vertices (N>=3), coordinates in [-32,32]
vector<pii> gen_convex_polygon(int N){
    vector<pii> res;
    while(true){
        res.clear();
        double base = uniform_real_distribution<double>(0,TWO_PI)(rng);
        set<pii> seen;
        for(int i=0;i<N;i++){
            double ang = base + i* TWO_PI / N + uniform_real_distribution<double>(-TWO_PI/(2*N), TWO_PI/(2*N))(rng);
            ll r = rnd_ll(5,30); // radius
            ll x = ll(round(r * cos(ang)));
            ll y = ll(round(r * sin(ang)));
            pii p = {x,y};
            if(seen.count(p)) { res.clear(); break; }
            seen.insert(p);
            res.push_back(p);
        }
        if(res.size()!=N) continue; // duplicate
        // no collinear consecutive triples
        bool ok = true;
        for(int i=0;i<N;i++){
            int a = (i-1+N)%N;
            int b = i;
            int c = (i+1)%N;
            if(orient(res[a],res[b],res[c])==0){ ok=false; break; }
        }
        if(!ok) continue;
        // check no self-intersection (nonadjacent edges)
        for(int i=0;i<N;i++){
            for(int j=i+1;j<N;j++){
                if(j==i) continue;
                int nexti = (i+1)%N;
                int nextj = (j+1)%N;
                if(i==j) continue;
                if(nexti==j || nextj==i) continue; // adjacent
                if(i==0 && j==N-1) continue; // also adjacent
                if(seg_intersect(res[i],res[nexti],res[j],res[nextj])){
                    ok=false; break;
                }
            }
            if(!ok) break;
        }
        if(!ok) continue;
        return res;
    }
}

// generate very large convex polygon (N=3000) radius 1e6, coordinates within 1e9
vector<pii> gen_large_polygon(int N){
    vector<pii> res;
    double base = uniform_real_distribution<double>(0,TWO_PI)(rng);
    for(int i=0;i<N;i++){
        double ang = base + i* TWO_PI / N;
        ll r = 1000000LL;
        ll x = ll(round(r * cos(ang)));
        ll y = ll(round(r * sin(ang)));
        res.push_back({x,y});
    }
    return res;
}

// ----------------- main -----------------
int main(int argc, char** argv){
    rng.seed( atoll(argv[1]) );
    bool big = (argc>2 && strcmp(argv[2],"big")==0);
    if(big){
        int T=1;
        cout<<T<<"\n\n";
        int N=3000;
        cout<<N<<"\n";
        auto pts = gen_large_polygon(N);
        for(auto &p: pts) cout<<p.first<<" "<<p.second<<"\n";
    }else{
        int T = rnd_int(20,50);
        cout<<T<<"\n";
        for(int tc=0; tc<T; ++tc){
            cout<<"\n";
            int N = rnd_int(1,12);
            cout<<N<<"\n";
            vector<pii> pts;
            if(N>=3) pts = gen_convex_polygon(N);
            else{
                // random points may duplicate
                for(int i=0;i<N;i++){
                    ll x = rnd_ll(-30,30);
                    ll y = rnd_ll(-30,30);
                    pts.push_back({x,y});
                }
            }
            for(auto &p: pts) cout<<p.first<<" "<<p.second<<"\n";
        }
    }
    return 0;
}
