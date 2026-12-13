// 凸多角形の全和点を列挙し、凸包を求める単純実装
// 修正: hull を最も低い左の頂点から開始するように回転させる
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Point {
    ll x, y;
    bool operator<(Point const& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(Point const& other) const { return x == other.x && y == other.y; }
};

static __int128 cross(Point const& o, Point const& a, Point const& b) {
    return (__int128)(a.x - o.x) * (b.y - o.y) - (__int128)(a.y - o.y) * (b.x - o.x);
}

vector<Point> convex_hull(vector<Point> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;
    vector<Point> lower, upper;
    for (auto const& p : pts) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower[lower.size()-1], p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = (int)pts.size()-1; i >= 0; --i) {
        Point const& p = pts[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper[upper.size()-1], p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    vector<Point> hull = lower;
    hull.insert(hull.end(), upper.begin(), upper.end());
    return hull;
}

// Rotate hull so that it starts at the lowest-leftmost vertex
static void rotate_to_lowest_leftmost(vector<Point>& V) {
    if (V.empty()) return;
    int idx = 0;
    for (int i = 1; i < (int)V.size(); ++i) {
        if (V[i].y < V[idx].y || (V[i].y == V[idx].y && V[i].x < V[idx].x))
            idx = i;
    }
    if (idx == 0) return;
    vector<Point> tmp;
    tmp.reserve(V.size());
    tmp.insert(tmp.end(), V.begin()+idx, V.end());
    tmp.insert(tmp.end(), V.begin(), V.begin()+idx);
    V.swap(tmp);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int n1,n2;
        cin >> n1 >> n2;
        vector<Point> P(n1), Q(n2);
        for(int i=0;i<n1;++i) cin >> P[i].x >> P[i].y;
        for(int i=0;i<n2;++i) cin >> Q[i].x >> Q[i].y;
        vector<Point> all;
        all.reserve((size_t)n1*n2);
        for(auto const& p:P) for(auto const& q:Q) all.emplace_back(p.x+q.x, p.y+q.y);
        vector<Point> hull = convex_hull(all);
        rotate_to_lowest_leftmost(hull);
        cout << hull.size() << "\n";
        for(const auto& pt:hull){
            cout << pt.x << " " << pt.y << "\n";
        }
    }
    return 0;
}
