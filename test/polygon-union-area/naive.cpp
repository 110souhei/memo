// test/polygon-union-area/naive.cpp
/* 
   brute force polygon union area
   --------------------------------
   For each test case, we compute the union area of up to 4 simple polygons
   (or 100 in big mode) by enumerating vertical slabs between all distinctive
   x‑coordinates of vertices and interior segment intersections.  Inside each
   slab we shoot a vertical line exactly in the middle, find the intersection
   y‑values with every polygon, form the interior intervals, unite all
   intervals from all polygons, and integrate the area on that slab.
*/

#include <bits/stdc++.h>
using namespace std;

struct Point{
    long long x,y;
};

using ld = long double;
const ld EPS=1e-12L;

__int128 cross(const Point&a,const Point&b,const Point&c){
    return (__int128)(b.x-a.x)*(c.y-a.y)-(__int128)(b.y-a.y)*(c.x-a.x);
}

/* check if p lies on segment ab */
bool onSegment(const Point&a,const Point&b,const Point&p){
    if(min(a.x,b.x) <= p.x && p.x <= max(a.x,b.x) &&
       min(a.y,b.y) <= p.y && p.y <= max(a.y,b.y)){
        return cross(a,b,p)==0;
    }
    return false;
}

/* proper intersection of non‑collinear segments AB and CD */
bool intersectSegment(const Point&a,const Point&b,const Point&c,const Point&d,ld &ix){
    __int128 o1=cross(a,b,c);
    __int128 o2=cross(a,b,d);
    __int128 o3=cross(c,d,a);
    __int128 o4=cross(c,d,b);

    /* ignore collinear interior intersections – they are handled by onSegment
       below and produce the same x anyway */
    if(o1==0 || o2==0 || o3==0 || o4==0) return false;

    if( ( (o1>0)!=(o2>0) ) && ( (o3>0)!=(o4>0) ) ){
        ld ax=a.x, ay=a.y, bx=b.x, by=b.y;
        ld cx=c.x, cy=c.y, dx=d.x, dy=d.y;
        ld denom = (ax - bx)*(cy - dy) - (ay - by)*(cx - dx);
        if(fabsl(denom) < 1e-18L) return false;
        ld t = ((ax - cx)*(cy - dy) - (ay - cy)*(cx - dx))/denom;
        ix = ax + t*(bx-ax);
        return true;
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin>>T)) return 0;
    for(int cs=0; cs<T; ++cs){
        int N; cin>>N;
        vector<vector<Point>> polys(N);
        for(int i=0;i<N;++i){
            int V; cin>>V;
            polys[i].resize(V);
            for(int j=0;j<V;++j) cin>>polys[i][j].x>>polys[i][j].y;
        }

        /* ---- gather all x-coordinates ---- */
        vector<ld> xs;
        for(const auto& poly:polys){
            for(const auto& p:poly) xs.push_back((ld)p.x);
        }
        // intersections of edges from different polygons
        for(int i=0;i<N;++i){
            int Vi = polys[i].size();
            for(int j=i+1;j<N;++j){
                int Vj = polys[j].size();
                for(int a=0;a<Vi;++a){
                    Point A = polys[i][a];
                    Point B = polys[i][(a+1)%Vi];
                    for(int b=0;b<Vj;++b){
                        Point C = polys[j][b];
                        Point D = polys[j][(b+1)%Vj];
                        ld ix;
                        if(intersectSegment(A,B,C,D,ix))
                            xs.push_back(ix);
                        /* also add endpoint intersections */
                        if(onSegment(A,B,C)) xs.push_back((ld)C.x);
                        if(onSegment(A,B,D)) xs.push_back((ld)D.x);
                        if(onSegment(C,D,A)) xs.push_back((ld)A.x);
                        if(onSegment(C,D,B)) xs.push_back((ld)B.x);
                    }
                }
            }
        }
        sort(xs.begin(),xs.end());
        vector<ld> xs2;
        for(ld x:xs){
            if(xs2.empty() || fabsl(x - xs2.back())>1e-9L) xs2.push_back(x);
        }
        /* ---- sweep over slabs ---- */
        ld area=0;
        for(size_t k=0;k+1<xs2.size();++k){
            ld xl=xs2[k], xr=xs2[k+1];
            if(xr-xl<EPS) continue;
            ld mid=(xl+xr)/2.0L;
            vector<pair<ld,ld>> allIntervals;
            for(const auto& poly:polys){
                vector<ld> ys;
                int V=poly.size();
                for(int i=0;i<V;++i){
                    Point a=poly[i], b=poly[(i+1)%V];
                    if( (a.x<mid && mid<b.x) || (b.x<mid && mid<a.x) ){
                        if(a.x!=b.x){
                            ld y=a.y + (mid - a.x)*(b.y - a.y)/(b.x - a.x);
                            ys.push_back(y);
                        }
                    }
                }
                sort(ys.begin(),ys.end());
                for(size_t i=0;i+1<ys.size();i+=2){
                    if(ys[i+1]-ys[i]>EPS)
                        allIntervals.push_back({ys[i],ys[i+1]});
                }
            }
            sort(allIntervals.begin(),allIntervals.end(),
                 [](const auto&p1,const auto&p2){return p1.first<p2.first;});
            ld len=0;
            ld curL=0, curR=0; bool started=false;
            for(const auto& seg:allIntervals){
                ld l=seg.first, r=seg.second;
                if(!started){ curL=l; curR=r; started=true;}
                else if(l<=curR+EPS){ curR=max(curR,r);}
                else{ len += curR - curL; curL=l; curR=r;}
            }
            if(started) len += curR - curL;
            area += (xr - xl) * len;
        }
        printf("%.9Lf\n",area);
    }
    return 0;
}
