#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/voronoi-diagram.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int N;
        double B;
        cin >> N >> B;
        vector<IPoint> sites(N);
        for(int i=0;i<N;i++){
            ll x,y; cin>>x>>y;
            sites[i]={x,y};
        }
        vector<vector<DPoint>> cells = voronoi_cells(sites,B);
        long double totalArea=0;
        cout<<fixed<<setprecision(9);
        for(int i=0;i<N;i++){
            const vector<DPoint>& poly=cells[i];
            int m=poly.size();
            long double area=0;
            if(m>=3){
                for(int j=0;j<m;j++){
                    int k=(j+1)%m;
                    area += (long double)poly[j].first*poly[k].second -
                            (long double)poly[k].first*poly[j].second;
                }
                area = fabsl(area)*0.5L;
            }else area=0;
            totalArea+=area;
            cout<<setprecision(9)<<fixed<< (double)area <<'\n';
        }
        long double boxArea = 4.0L * (long double)B * (long double)B;
        if(fabsl(totalArea - boxArea) <= 1e-6L) cout<<"OK\n";
        else cout<<"BAD\n";
    }
    return 0;
}
