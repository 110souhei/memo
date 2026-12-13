// 直交線分法による凸多角形の積分的交差面積を直接計算する直感的実装
#include <bits/stdc++.h>
using namespace std;
using ld = long double;
const ld EPS = 1e-12L;

// ------------- 直線と線分の交点計算 -----------------
bool seg_intersect(const pair<ld,ld>& a1, const pair<ld,ld>& a2,
                   const pair<ld,ld>& b1, const pair<ld,ld>& b2,
                   ld& ix, ld& iy)
{
    ld r1x = a2.first - a1.first, r1y = a2.second - a1.second;
    ld r2x = b2.first - b1.first, r2y = b2.second - b1.second;
    ld denom = r1x*r2y - r1y*r2x;
    if (fabsl(denom) < EPS) return false;           // 平行または重なり
    ld t = ((b1.first - a1.first)*r2y - (b1.second - a1.second)*r2x) / denom;
    ld u = ((b1.first - a1.first)*r1y - (b1.second - a1.second)*r1x) / denom;
    if (t < -EPS || t > 1.0L+EPS || u < -EPS || u > 1.0L+EPS) return false;
    ix = a1.first + t*r1x;
    iy = a1.second + t*r1y;
    return true;
}

// ------------- あるxでの凸多角形の垂直線との交点 -----------------
vector<ld> vert_intersections(const vector<pair<ld,ld>>& poly, ld xm)
{
    vector<ld> ys;
    int n = poly.size();
    if (!n) return ys;
    for (int i=0;i<n;i++){
        ld x1=poly[i].first, y1=poly[i].second;
        ld x2=poly[(i+1)%n].first, y2=poly[(i+1)%n].second;
        if (fabsl(x1-x2) < EPS){                      // 垂直辺
            if (fabsl(xm - x1) < EPS){
                ys.push_back(y1);
                ys.push_back(y2);
            }
            continue;
        }
        if ((xm - x1)*(xm - x2) <= EPS){              // xm は x1~x2 の間にある
            ld t = (xm - x1)/(x2 - x1);
            ld y = y1 + t*(y2 - y1);
            ys.push_back(y);
        }
    }
    return ys;
}

// ------------- メイン -----------------
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0;tc<T;tc++){
        int N,M;
        cin>>N>>M;
        vector<pair<ld,ld>> P(N), Q(M);
        for(int i=0;i<N;i++){
            long long x,y;cin>>x>>y;
            P[i]={x,y};
        }
        for(int i=0;i<M;i++){
            long long x,y;cin>>x>>y;
            Q[i]={x,y};
        }
        if(N==0 || M==0){
            printf("0.000000000\n");
            continue;
        }
        // 交点のx座標収集
        vector<ld> xs;
        xs.reserve(N+M+N*M);
        for(int i=0;i<N;i++) xs.push_back(P[i].first);
        for(int i=0;i<M;i++) xs.push_back(Q[i].first);
        for(int i=0;i<N;i++){
            for(int j=0;j<M;j++){
                ld ix,iy;
                if(seg_intersect(P[i],P[(i+1)%N],Q[j],Q[(j+1)%M],ix,iy)){
                    xs.push_back(ix);
                }
            }
        }
        sort(xs.begin(), xs.end());
        vector<ld> ux;
        ux.reserve(xs.size());
        for(ld v:xs){
            if(ux.empty() || fabsl(v-ux.back())>EPS) ux.push_back(v);
        }
        ld area = 0.0L;
        for(size_t k=0;k+1<ux.size();k++){
            ld x1=ux[k], x2=ux[k+1];
            if(x1==x2) continue;
            ld xm = (x1+x2)*0.5L;
            auto yP = vert_intersections(P, xm);
            auto yQ = vert_intersections(Q, xm);
            if(yP.empty() || yQ.empty()) continue;
            ld loP=*min_element(yP.begin(), yP.end());
            ld hiP=*max_element(yP.begin(), yP.end());
            ld loQ=*min_element(yQ.begin(), yQ.end());
            ld hiQ=*max_element(yQ.begin(), yQ.end());
            ld overlap = min(hiP,hiQ) - max(loP,loQ);
            if(overlap>0) area += (x2-x1)*overlap;
        }
        printf("%.9Lf\n", area);
    }
    return 0;
}
