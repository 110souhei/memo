// すべての辺・頂点を列挙して最小距離を直接計算する

#include <bits/stdc++.h>
using namespace std;
struct Point{ long long x,y; };
using ll = long long;
using ld = long double;

ll cross(const Point& a,const Point& b){ return a.x*b.y-a.y*b.x; }
Point sub(const Point& a,const Point& b){ return {a.x-b.x,a.y-b.y}; }

bool onSegment(const Point& a,const Point& b,const Point& p){
    return min(a.x,b.x)<=p.x && p.x<=max(a.x,b.x) &&
           min(a.y,b.y)<=p.y && p.y<=max(a.y,b.y);
}
int orientation(const Point& a,const Point& b,const Point& c){
    ll v = cross(sub(b,a),sub(c,a));
    if(v==0) return 0;
    return v>0?1:2; // 1:ccw, 2:cw
}
bool segIntersect(const Point& a,const Point& b,const Point& c,const Point& d){
    int o1=orientation(a,b,c), o2=orientation(a,b,d),
        o3=orientation(c,d,a), o4=orientation(c,d,b);
    if(o1!=o2 && o3!=o4) return true;
    if(o1==0 && onSegment(a,b,c)) return true;
    if(o2==0 && onSegment(a,b,d)) return true;
    if(o3==0 && onSegment(c,d,a)) return true;
    if(o4==0 && onSegment(c,d,b)) return true;
    return false;
}
bool pointInConvex(const vector<Point>& poly,const Point& p){
    int n=poly.size();
    for(int i=0;i<n;i++){
        int j=(i+1)%n;
        if(cross(sub(poly[j],poly[i]),sub(p,poly[i]))<0) return false;
    }
    return true;
}
inline ld dist2(const Point& a,const Point& b){
    ld dx=a.x-b.x, dy=a.y-b.y;
    return dx*dx+dy*dy;
}
ld pointSegDist2(const Point& p,const Point& a,const Point& b){
    Point ab=sub(b,a);
    ld len2=(ld)ab.x*ab.x+(ld)ab.y*ab.y;
    if(len2==0) return dist2(p,a);
    ld t=((ld)(p.x-a.x)*ab.x + (ld)(p.y-a.y)*ab.y)/len2;
    if(t<0) t=0;
    if(t>1) t=1;
    ld projx = (ld)a.x + t*ab.x;
    ld projy = (ld)a.y + t*ab.y;
    ld dx = (ld)p.x-projx, dy = (ld)p.y-projy;
    return dx*dx+dy*dy;
}
ld segSegDist2(const Point& a,const Point& b,const Point& c,const Point& d){
    ld d1=pointSegDist2(a,c,d);
    ld d2=pointSegDist2(b,c,d);
    ld d3=pointSegDist2(c,a,b);
    ld d4=pointSegDist2(d,a,b);
    return min(min(d1,d2),min(d3,d4));
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin>>T)) return 0;
    for(int tc=0;tc<T;tc++){
        int nP,nQ;
        cin>>nP>>nQ;
        vector<Point>P(nP),Q(nQ);
        for(int i=0;i<nP;i++) cin>>P[i].x>>P[i].y;
        for(int i=0;i<nQ;i++) cin>>Q[i].x>>Q[i].y;
        bool zero=false;
        // edge intersections
        for(int i=0;i<nP;i++){
            int j=(i+1)%nP;
            for(int k=0;k<nQ;k++){
                int l=(k+1)%nQ;
                if(segIntersect(P[i],P[j],Q[k],Q[l])){
                    zero=true; break;
                }
            }
            if(zero) break;
        }
        // vertex inside other
        if(!zero){
            for(const auto& pt:P){
                if(pointInConvex(Q,pt)){ zero=true; break; }
            }
        }
        if(!zero){
            for(const auto& pt:Q){
                if(pointInConvex(P,pt)){ zero=true; break; }
            }
        }
        ld ans=0;
        if(zero){
            ans=0;
        }else{
            ld minD2=1e100L;
            for(int i=0;i<nP;i++){
                int j=(i+1)%nP;
                for(int k=0;k<nQ;k++){
                    int l=(k+1)%nQ;
                    ld d2=segSegDist2(P[i],P[j],Q[k],Q[l]);
                    if(d2<minD2) minD2=d2;
                }
            }
            ans = sqrt(minD2);
        }
        printf("%.6f\n", (double)ans);
    }
    return 0;
}
