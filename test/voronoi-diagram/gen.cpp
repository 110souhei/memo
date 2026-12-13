// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の構成に従う:
//   N B          (B は数値, ここでは整数)
//   N 行の "x y" (サイト座標, 整数, 座標は N ずつ厳密に異なる)
//   ただし空行以外は存在しない。
//   big モードでは T=1、N=2000、B=1e9、座標は -1e9..1e9 の範囲で生成する。
//
// 答え: 各ケースについて、N 行にセル i の面積を 9 桁の小数点を付加して
//   1 行に 1 個ずつ出力する。 その後に 1 行で「OK」か「BAD」を出力する。
//   「OK」は面積の合計が (2B)^2 と 1e-6 以内で一致する場合。
//   「BAD」はそれ以外の場合。
//
//   例:
//   12.345678901
//   23.456789012
//   OK
//   ...
//

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ユニークな整数ペアを生成
vector<pair<ll,ll>> unique_sites(mt19937_64& rng, int n, ll lo, ll hi) {
    unordered_set<ll> seen;
    vector<pair<ll,ll>> sites;
    sites.reserve(n);
    uniform_int_distribution<ll> dist(lo, hi);
    while((int)sites.size()<n){
        ll x=dist(rng), y=dist(rng);
        ll key=(x<<32)^y;
        if(seen.insert(key).second){
            sites.emplace_back(x,y);
        }
    }
    return sites;
}

int main(int argc, char** argv){
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc>2 && string(argv[2])=="big");

    if(big){
        int T = 1;
        cout<<T<<"\n";
        int N = 2000;
        double B = 1e9;
        cout<<"\n"<<N<<" "<<B<<"\n";
        auto sites = unique_sites(rng, N, -1000000000LL, 1000000000LL);
        for(auto [x,y]: sites){
            cout<<x<<" "<<y<<"\n";
        }
        return 0;
    }

    const int T = 20;
    cout<<T<<"\n";

    // 事前に定義したケース
    vector<pair<int, vector<pair<ll,ll>>>> cases;

    // N=1
    cases.push_back({1, {{0,0}}});

    // N=2
    {
        int N=2;
        auto s = unique_sites(rng, N, -10, 10);
        cases.push_back({N, s});
    }

    // 4 collinear on x-axis
    {
        int N=4;
        vector<pair<ll,ll>> s={{-10,0},{-5,0},{0,0},{5,0}};
        cases.push_back({N, s});
    }

    // 6 points on circle radius 10 (integer)
    {
        int N=6;
        vector<pair<ll,ll>> s={{10,0},{5,8},{-5,8},{-10,0},{-5,-8},{5,-8}};
        cases.push_back({N, s});
    }

    // Extremes in [-10,10]
    {
        int N=5;
        vector<pair<ll,ll>> s={{-10,-10},{-10,10},{10,-10},{10,10},{0,0}};
        cases.push_back({N, s});
    }

    // 1. Random N between 1~8
    uniform_int_distribution<int> distN(1,8);
    while((int)cases.size()<T){
        int N = distN(rng);
        auto s = unique_sites(rng, N, -10, 10);
        cases.push_back({N, s});
    }

    const double B = 20.0;
    for(int ci=0; ci<T; ++ci){
        cout<<"\n"<<cases[ci].first<<" "<<B<<"\n";
        for(auto [x,y]: cases[ci].second){
            cout<<x<<" "<<y<<"\n";
        }
    }
    return 0;
}
