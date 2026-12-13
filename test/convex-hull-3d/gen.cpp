// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   N
//   N 行の "x y z" (点座標)
//   big モードでは T=1、N=3000、座標は -1000000..1000000 の範囲で生成する。
//   すべての点は整数座標で、重複が無く、一般位置（4点共面でない）
//   を満たす。
//
// 答え: それぞれのケースについて 3 行で回答する。
//   1 行目: F （凸包面の数）
//   2 行目: V （6×体積）
//   3 行目以降: F 行に 1 つずつ面の頂点番号 a b c を昇順に並べ、全体を昇順にソートしたもの（番号は 0 から N-1 まで）

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using P3 = array<ll,3>;

// orientation of tetrahedron (a,b,c,d): signed volume * 6
__int128 orient(const P3& a,const P3& b,const P3& c,const P3& d){
    __int128 x1=b[0]-a[0], y1=b[1]-a[1], z1=b[2]-a[2];
    __int128 x2=c[0]-a[0], y2=c[1]-a[1], z2=c[2]-a[2];
    __int128 x3=d[0]-a[0], y3=d[1]-a[1], z3=d[2]-a[2];
    __int128 cx=y1*z2 - z1*y2;
    __int128 cy=z1*x2 - x1*z2;
    __int128 cz=x1*y2 - y1*x2;
    return cx*x3 + cy*y3 + cz*z3;
}

bool coplanar(const P3& a,const P3& b,const P3& c,const P3& d){
    return orient(a,b,c,d)==0;
}

int main(int argc,char**argv){
    if(argc<2){ cerr<<"seed required\n"; return 0; }
    mt19937_64 rng( atoll(argv[1]) );
    bool big = (argc>2 && string(argv[2])=="big");

    if(big){
        int T=1;
        cout<<T<<"\n\n";
        int N=3000;
        cout<<N<<"\n";
        uniform_int_distribution<ll> dist(-1000000,1000000);
        unordered_set<long long> seen;
        seen.reserve(N*2);
        while((int)seen.size()<N){
            ll v = (dist(rng)<<32) ^ dist(rng);
            if(seen.insert(v).second){
                ll x=v%2000001-1000000;
                ll y=(v>>32)%2000001-1000000;
                ll z=(v>>1)%2000001-1000000;
                cout<<x<<" "<<y<<" "<<z<<"\n";
            }
        }
    }else{
        uniform_int_distribution<int> tdis(20,50);
        uniform_int_distribution<int> ndis(0,10);
        uniform_int_distribution<int> coord(-10,10);
        int T = tdis(rng);
        cout<<T<<"\n";
        for(int tc=0; tc<T; ++tc){
            cout<<"\n";
            int N;
            vector<P3> pts;
            while(true){
                N = ndis(rng);
                pts.clear();
                pts.reserve(N);
                unordered_set<ll> uniq;
                bool ok=true;
                for(int i=0;i<N;i++){
                    ll x=coord(rng), y=coord(rng), z=coord(rng);
                    ll key = (x<<40)|(y<<20)|z;
                    if(!uniq.insert(key).second){ ok=false; break; }
                    pts.push_back({x,y,z});
                }
                if(!ok) continue;
                if(N>=4){
                    bool gen=false;
                    for(int i=0;i<N && !gen;i++)
                        for(int j=i+1;j<N && !gen;j++)
                            for(int k=j+1;k<N && !gen;k++)
                                for(int l=k+1;l<N && !gen;l++)
                                    if(coplanar(pts[i],pts[j],pts[k],pts[l])){
                                        gen=true; // reject
                                    }
                    if(gen) continue;
                }
                break; // accepted
            }
            cout<<N<<"\n";
            for(int i=0;i<N;i++)
                cout<<pts[i][0]<<" "<<pts[i][1]<<" "<<pts[i][2]<<"\n";
        }
    }
    return 0;
}
