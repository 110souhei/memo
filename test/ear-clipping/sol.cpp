#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/ear-clipping.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int N;
        cin>>N;
        vector<pair<ll,ll>> pts(N);
        for(auto& p: pts) cin>>p.first>>p.second;
        // area2
        __int128 s = 0;
        for(int i=0;i<N;i++){
            int j=(i+1)%N;
            s += (__int128)pts[i].first*pts[j].second - (__int128)pts[i].second*pts[j].first;
        }
        long long area2 = (long long)(s>=0? s: -s);
        // ear clipping
        vector<array<int,3>> tris = ear_clipping(pts);
        int triangles = (int)tris.size();
        int flag = 1;
        if(triangles==0){
            // No triangles: vacuously satisfies all conditions
            flag = 1;
        }else{
            // orientation helper
            auto orient = [&](int a,int b,int c)->ll{
                return (pts[b].first-pts[a].first)*(pts[c].second-pts[a].second)
                     - (pts[b].second-pts[a].second)*(pts[c].first-pts[a].first);
            };
            // check all triangles positive area
            for(auto &t: tris){
                ll c = orient(t[0],t[1],t[2]);
                if(c==0){
                    flag = 0; break;
                }
                // check any other point inside
                for(int p=0;p<N;p++){
                    if(p==t[0]||p==t[1]||p==t[2]) continue;
                    ll o1 = orient(t[0],t[1],p);
                    ll o2 = orient(t[1],t[2],p);
                    ll o3 = orient(t[2],t[0],p);
                    if(o1>0 && o2>0 && o3>0) { flag = 0; break; }
                    if(o1<0 && o2<0 && o3<0) { flag = 0; break; }
                }
                if(flag==0) break;
            }
            if(flag==0) flag = 0;
        }
        cout<<triangles<<" "<<area2<<" "<<flag<<"\n";
    }
    return 0;
}
