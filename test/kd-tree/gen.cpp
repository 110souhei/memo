// 使い方: gen <seed> [big]
// 出力: まず T を出力し、そのあと各ケースは空行に続けて次の形式で構成される。
//   N Q              (点の数 N とクエリ数 Q)
//   N 行:  "x y"     (各点の座標、整数、-10^9 ≦ x,y ≦ 10^9)
//   Q 行:  "type args..."
//
//   type = 0  -> 最近距離クエリ:  x y   （点 (x,y) からの最小二乗距離を出力）
//   type = 1  -> 矩形内点数クエリ: x1 x2 y1 y2  （x1 ≤ x ≤ x2, y1 ≤ y ≤ y2 の点数を出力）
//
// すべてのケースで N ≥ 1 が保証される。小さいケースでは 1 ≦ N ≦ 8、0 ≦ x,y ≦ 10 が多い。  
//  big モードでは T = 1、N = Q = 200000、座標は -10^9 ≦ x,y ≦ 10^9 の範囲でランダムに生成する。
//
// 答え: 各クエリに対し、正解値（最小二乗距離または点数）を 1 行ずつ出力する。  
//  例えば:
//
//   13
//   12
//
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    mt19937_64 rng( atoll(argv[1]) );
    bool big = (argc > 2 && string(argv[2]) == "big");
    int T;
    const ll LIM = 1000000000LL; // 1e9
    if(big){
        T = 1;
    }else{
        uniform_int_distribution<int> dT(20,50);
        T = dT(rng);
    }
    cout << T << '\n';
    uniform_int_distribution<int> dSmallN(1,8);
    uniform_int_distribution<int> dSmallQ(1,10);
    uniform_int_distribution<int> dCoord(0,10);
    uniform_int_distribution<int> dType(0,1);
    // small ranges
    for(int tc=0; tc<T; ++tc){
        cout << '\n'; // empty line before case
        int N,Q;
        if(big){
            N=Q=200000;
        }else{
            N = dSmallN(rng);
            Q = dSmallQ(rng);
        }
        cout << N << ' ' << Q << '\n';
        // points
        for(int i=0;i<N;i++){
            ll x,y;
            if(big){
                uniform_int_distribution<ll> dBig(-LIM,LIM);
                x = dBig(rng); y = dBig(rng);
            }else{
                x = dCoord(rng); y = dCoord(rng);
            }
            cout << x << ' ' << y << '\n';
        }
        // queries
        for(int i=0;i<Q;i++){
            int type = big ? dType(rng) : dType(rng);
            cout << type << ' ';
            if(type==0){
                ll x,y;
                if(big){
                    uniform_int_distribution<ll> dBig(-LIM,LIM);
                    x = dBig(rng); y = dBig(rng);
                }else{
                    x = dCoord(rng); y = dCoord(rng);
                }
                cout << x << ' ' << y << '\n';
            }else{
                ll x1,x2,y1,y2;
                if(big){
                    uniform_int_distribution<ll> dBig(-LIM,LIM);
                    x1 = dBig(rng); x2 = dBig(rng);
                    y1 = dBig(rng); y2 = dBig(rng);
                }else{
                    x1 = dCoord(rng); x2 = dCoord(rng);
                    y1 = dCoord(rng); y2 = dCoord(rng);
                }
                if(x1 > x2) swap(x1,x2);
                if(y1 > y2) swap(y1,y2);
                cout << x1 << ' ' << x2 << ' ' << y1 << ' ' << y2 << '\n';
            }
        }
    }
    return 0;
}
