#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/convex-hull-3d.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int N;
        cin>>N;
        vector<array<ll,3>> ps(N);
        for(int i=0;i<N;i++){
            cin>>ps[i][0]>>ps[i][1]>>ps[i][2];
        }
        auto faces = ConvexHull3D::convex_hull_3d(ps);
        int F = faces.size();
        cout<<F<<"\n";
        __int128 vol6=0;
        for(auto &f: faces){
            int a=f[0], b=f[1], c=f[2];
            const array<ll,3> &A=ps[a], &B=ps[b], &C=ps[c];
            __int128 cx = (__int128)B[1]*C[2] - (__int128)B[2]*C[1];
            __int128 cy = (__int128)B[2]*C[0] - (__int128)B[0]*C[2];
            __int128 cz = (__int128)B[0]*C[1] - (__int128)B[1]*C[0];
            vol6 += (__int128)A[0]*cx + (__int128)A[1]*cy + (__int128)A[2]*cz;
        }
        if(vol6<0) vol6 = -vol6;
        cout<<(long long)vol6<<"\n";
        vector<array<int,3>> sortedFaces;
        sortedFaces.reserve(F);
        for(auto f : faces){
            sort(begin(f), end(f));
            sortedFaces.push_back(f);
        }
        sort(begin(sortedFaces), end(sortedFaces));
        for(auto f: sortedFaces){
            cout<<f[0]<<" "<<f[1]<<" "<<f[2]<<"\n";
        }
    }
    return 0;
}
