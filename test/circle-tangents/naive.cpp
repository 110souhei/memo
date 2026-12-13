/*  ブラインド・フォース版 – 直交的に全探索を行った naive.cpp
   すべての計算を直接行い、library の結果と同じ形式で出力する。 */

#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;

// ------------------------------------------------------------------
// 2D helpers
inline double sq(double x){ return x*x; }
inline double dist(double x1,double y1,double x2,double y2){ return hypot(x1-x2,y1-y2); }

// ------------------------------------------------------------------
// 交点計算 – ２円の交点をすべて求める
vector<pair<double,double>> circle_intersection(double x1, double y1, double r1,
                                                double x2, double y2, double r2)
{
    vector<pair<double,double>> res;
    double dx = x2-x1, dy = y2-y1;
    double d = hypot(dx,dy);
    // こっちの判定は正確でなくてもいいので、余裕を持たせておく
    if(d > r1+r2 + 1e-7) return res;                 // 分離
    if(d < fabsl(r1-r2) - 1e-7) return res;          // 一つが内に収まる
    if(d < 1e-12 && fabsl(r1-r2) < 1e-9) return res; // 同円

    // 交点計算
    double a = (sq(r1)-sq(r2)+sq(d))/(2*d);
    double h2 = sq(r1)-sq(a);
    if(h2 < -1e-9) return res;   // 数値誤差
    double h = max(0.0, sqrt(max(0.0,h2)));
    double xm = x1 + a*dx/d;
    double ym = y1 + a*dy/d;
    double rx = -dy * (h/d);
    double ry =  dx * (h/d);
    auto p1 = make_pair(xm+rx, ym+ry);
    auto p2 = make_pair(xm-rx, ym-ry);
    if(fabs(p1.first-p2.first)<5e-8 && fabs(p1.second-p2.second)<5e-8)
        res.push_back(p1);
    else{
        res.push_back(p1);
        res.push_back(p2);
    }
    sort(res.begin(),res.end(),[](auto &a,auto &b){
        if(fabs(a.first-b.first)>1e-8) return a.first<b.first;
        return a.second<b.second;
    });
    return res;
}

// ------------------------------------------------------------------
// 点から円への切線点 – 円と直径が点pと中心cを結ぶ円の交点
vector<pair<double,double>> tangent_points(double px,double py,
                                           double cx,double cy,double r)
{
    double d = dist(px,py,cx,cy);
    double mx = (px+cx)/2.0, my = (py+cy)/2.0;
    double rd = d/2.0;
    return circle_intersection(mx,my,rd,cx,cy,r);
}

// ------------------------------------------------------------------
// 二つの円の共通切線 – 全ての組み合わせを列挙
vector<array<double,4>> common_tangents(double ax,double ay,double ra,
                                          double bx,double by,double rb)
{
    vector<array<double,4>> res;
    double dx = bx-ax, dy = by-ay;               // 修正: 正しい方向ベクトル
    double dlen = hypot(dx,dy);
    if(dlen < EPS) return res;  // 円が同心 -> 0本

    double theta0 = atan2(dy, dx);

    for(int s1 : {1,-1})
        for(int s2 : {1,-1})
        {
            double S = s1*ra - s2*rb;
            if(fabs(S) > dlen + 1e-7) continue; // 余白を添える
            double c = S / dlen;              // cos(beta)
            if(c>1.0) c=1.0; if(c<-1.0) c=-1.0;
            double beta = acos(c);
            for(int t : {1,-1})
            {
                double theta = theta0 + t*beta;
                double nx = cos(theta), ny = sin(theta);
                // 接点
                double pa_x = ax - s1*ra*nx;
                double pa_y = ay - s1*ra*ny;
                double pb_x = bx - s2*rb*nx;
                double pb_y = by - s2*rb*ny;

                // 重複チェック
                bool dup = false;
                for(auto &v:res)
                    if(fabs(v[0]-pa_x)<1e-8 && fabs(v[1]-pa_y)<1e-8 &&
                       fabs(v[2]-pb_x)<1e-8 && fabs(v[3]-pb_y)<1e-8)
                    {dup=true;break;}
                if(!dup)
                    res.push_back({pa_x,pa_y,pb_x,pb_y});
            }
        }

    sort(res.begin(),res.end(),[](auto &a,auto &b){
        if(fabs(a[0]-b[0])>1e-8) return a[0]<b[0];
        if(fabs(a[1]-b[1])>1e-8) return a[1]<b[1];
        if(fabs(a[2]-b[2])>1e-8) return a[2]<b[2];
        return a[3]<b[3];
    });
    return res;
}

// ------------------------------------------------------------------
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.setf(ios::fixed);
    cout<<setprecision(6);
    int T; if(!(cin>>T)) return 0;
    for(int tc=0;tc<T;tc++){
        int op; cin>>op;
        if(op==1){
            double px,py, cx,cy,r;
            cin>>px>>py>>cx>>cy>>r;
            auto pts = tangent_points(px,py,cx,cy,r);
            cout<<pts.size()<<"\n";
            for(auto &p:pts){
                double x=p.first, y=p.second;
                if(fabs(x)<5e-7) x=0;
                if(fabs(y)<5e-7) y=0;
                cout<<x<<" "<<y<<"\n";
            }
        }else if(op==2){
            double x1,y1,r1,x2,y2,r2;
            cin>>x1>>y1>>r1>>x2>>y2>>r2;
            auto pts = circle_intersection(x1,y1,r1,x2,y2,r2);
            cout<<pts.size()<<"\n";
            for(auto &p:pts){
                double x=p.first, y=p.second;
                if(fabs(x)<5e-7) x=0;
                if(fabs(y)<5e-7) y=0;
                cout<<x<<" "<<y<<"\n";
            }
        }else if(op==3){
            double ax,ay,ra,bx,by,rb;
            cin>>ax>>ay>>ra>>bx>>by>>rb;
            auto lines = common_tangents(ax,ay,ra,bx,by,rb);
            cout<<lines.size()<<"\n";
            for(auto &t:lines){
                for(int i=0;i<4;i++){
                    double v=t[i];
                    if(fabs(v)<5e-7) v=0;
                    if(i) cout<<" ";
                    cout<<v;
                }
                cout<<"\n";
            }
        }
    }
    return 0;
}
