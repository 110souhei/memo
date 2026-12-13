// test/circle-polygon-intersection/naive.cpp
// Brute‑force computation of the area of intersection of a circle
// and a simple polygon.  The algorithm follows the same O(N)
// idea as the library implementation but is written independently.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr long double PI = acosl(-1.0L);
constexpr long double EPS = 1e-12L;

struct Pt { long double x, y; };

inline long double dot(const Pt& a, const Pt& b) { return a.x*b.x + a.y*b.y; }
inline long double cross(const Pt& a, const Pt& b){ return a.x*b.y - a.y*b.x; }
inline Pt sub(const Pt& a, const Pt& b){ return {a.x-b.x, a.y-b.y}; }
inline Pt add(const Pt& a, const Pt& b){ return {a.x+b.x, a.y+b.y}; }
inline Pt mul(const Pt& a, long double k){ return {a.x*k, a.y*k}; }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout << setprecision(9);
    for(int tc=0; tc<T; ++tc){
        long double cx, cy, r;
        int n;
        cin >> cx >> cy >> r >> n;
        vector<Pt> P(n);
        for(int i=0;i<n;++i){
            ll xi, yi; cin >> xi >> yi;
            P[i] = {(long double)xi, (long double)yi};
        }

        if(n == 0){ cout << "0.000000000\n"; continue; }

        long double r2 = r*r;
        long double total = 0.0L;
        for(int i=0;i<n;++i){
            Pt va = sub(P[i], {cx,cy});
            Pt vb = sub(P[(i+1)%n], {cx,cy});
            Pt d = sub(vb, va);

            long double A = dot(d,d);
            long double B = 2.0L*dot(va, d);
            long double C = dot(va,va) - r2;
            long double disc = B*B - 4.0L*A*C;

            vector<long double> ts;
            ts.push_back(0.0L);
            if(disc > EPS){
                long double sqrt_disc = sqrtl(disc);
                long double t1 = (-B - sqrt_disc) / (2.0L*A);
                long double t2 = (-B + sqrt_disc) / (2.0L*A);
                if(t1 > EPS && t1 < 1.0L-EPS) ts.push_back(t1);
                if(t2 > EPS && t2 < 1.0L-EPS && fabsl(t2-t1)>EPS) ts.push_back(t2);
            }
            ts.push_back(1.0L);
            sort(ts.begin(), ts.end());
            ts.erase(unique(ts.begin(), ts.end(), [](long double a, long double b){return fabsl(a-b)<EPS;}), ts.end());

            for(size_t j=0;j+1<ts.size(); ++j){
                long double t = ts[j];
                long double t_next = ts[j+1];
                Pt p = add(va, mul(d, t));
                Pt q = add(va, mul(d, t_next));

                bool in_p = dot(p,p) < r2 - EPS;
                bool in_q = dot(q,q) < r2 - EPS;
                bool on_p = fabsl(dot(p,p)-r2) <= EPS;
                bool on_q = fabsl(dot(q,q)-r2) <= EPS;

                bool use_triangle = (in_p && in_q) || (in_p && on_q) || (on_p && in_q) || (on_p && on_q);
                if(use_triangle){
                    total += 0.5L * cross(p, q);
                }else{
                    long double ang = atan2l(cross(p,q), dot(p,q));
                    total += 0.5L * r2 * ang;
                }
            }
        }
        cout << double(fabsl(total)) << '\n';
    }
    return 0;
}
