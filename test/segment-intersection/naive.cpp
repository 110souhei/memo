// 補数線分の交差を O(N²) で判定する単純実装
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static inline ll cross(ll ax, ll ay, ll bx, ll by, ll cx, ll cy){
    return (bx-ax)*(cy-ay)-(by-ay)*(cx-ax);
}

bool onSegment(ll ax,ll ay,ll bx,ll by,ll cx,ll cy){
    // assume collinear
    if (min(ax,bx) <= cx && cx <= max(ax,bx) &&
        min(ay,by) <= cy && cy <= max(ay,by)) return true;
    return false;
}

bool segIntersect(ll ax,ll ay,ll bx,ll by,ll cx,ll cy,ll dx,ll dy){
    ll d1 = cross(ax,ay,bx,by,cx,cy);
    ll d2 = cross(ax,ay,bx,by,dx,dy);
    ll d3 = cross(cx,cy,dx,dy,ax,ay);
    ll d4 = cross(cx,cy,dx,dy,bx,by);

    if ((d1>0 && d2<0) || (d1<0 && d2>0)){
        if ((d3>0 && d4<0) || (d3<0 && d4>0))
            return true;
    }
    if (d1==0 && onSegment(ax,ay,bx,by,cx,cy)) return true;
    if (d2==0 && onSegment(ax,ay,bx,by,dx,dy)) return true;
    if (d3==0 && onSegment(cx,cy,dx,dy,ax,ay)) return true;
    if (d4==0 && onSegment(cx,cy,dx,dy,bx,by)) return true;

    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int N;
        cin>>N;
        vector<array<ll,4>> segs(N);
        for(int i=0;i<N;i++){
            cin>>segs[i][0]>>segs[i][1]>>segs[i][2]>>segs[i][3];
        }
        bool any=false;
        for(int i=0;i<N && !any;i++){
            for(int j=i+1;j<N;j++){
                if(segIntersect(segs[i][0],segs[i][1],segs[i][2],segs[i][3],
                                 segs[j][0],segs[j][1],segs[j][2],segs[j][3])){
                    any=true;
                    break;
                }
            }
        }
        cout<<(any?1:0)<<"\n";
    }
    return 0;
}
