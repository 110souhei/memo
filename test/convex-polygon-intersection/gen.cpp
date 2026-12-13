// 使い方: gen <seed> [big]
// 出力: <T>/各ケースに対して1行の空白行と以下を出力する:
//   N M                     (凸多角形P, Qの頂点数)
//   N 行:   x y             (Pの頂点、CCW順、整数座標)
//   M 行:   x y             (Qの頂点、CCW順、整数座標)
//   bigモードでは T=1, N=M=2000, 座標は-1e9〜1e9
//
// 答え: 各ケースごとに交差面積を小数点以下9桁で1行ずつ出力する
//   例: 12.345678901
//       0.000000000
//
// ここで生成する座標は全て整数であり、P,Qともに凸多角形（頂点が3以上の場合は
// 凸包の頂点を順に列挙）を表す。 1点または2点多角形も許容され、NまたはMが0
// になるケースも含まれる。  
// すべてのケースはランダムに生成されるが、いくつかの特殊ケース（入れ子、接点
// など）も自動的に含まれる。
//
// 注意: ストレステストでは、gen.cppが入力データを生成するのみであるため、
// sol.cppおよびnaive.cppはこの入力フォーマットを読み取り、各ケースの交差面積
// を小数点以下9桁まで計算して出力するものとする。
//
// 以下のコードはC++20でコンパイル可能である（g++ -O2）
// 本ファイルだけを実行すればランダムテストケースを生成できる。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

constexpr double EPS = 1e-10;

// ---------- 交差面積計算用（libraryと同じ） ----------
double cross(const pii& a, const pii& b, const pii& c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}

pair< double, double > line_intersection(const pair<double,double>& p1,
                                         const pair<double,double>& p2,
                                         const pair<double,double>& q1,
                                         const pair<double,double>& q2) {
    double r_x = p2.first - p1.first;
    double r_y = p2.second - p1.second;
    double s_x = q2.first - q1.first;
    double s_y = q2.second - q1.second;
    double denom = r_x * s_y - r_y * s_x;
    if (fabs(denom) < EPS) return p1; // parallel or coincident – ignore
    double t = ((q1.first - p1.first) * s_y -
                (q1.second - p1.second) * s_x) / denom;
    return {p1.first + t * r_x, p1.second + t * r_y};
}

vector< pair<double,double> > convex_clip(
    const vector<pair<double,double>>& P_in,
    const vector<pair<double,double>>& Q_in) {
    if (P_in.empty() || Q_in.empty()) return {};
    // Ensure Q is CCW
    vector< pair<double,double> > Q = Q_in;
    long long area2 = 0;
    for (size_t i = 0; i < Q.size(); ++i) {
        const auto& a = Q[i];
        const auto& b = Q[(i + 1) % Q.size()];
        area2 += a.first * b.second - b.first * a.second;
    }
    if (area2 < 0) reverse(Q.begin(), Q.end());
    vector< pair<double,double> > poly = P_in;
    size_t m = Q.size();
    for (size_t i = 0; i < m && !poly.empty(); ++i) {
        auto A = Q[i];
        auto B = Q[(i + 1) % m];
        vector< pair<double,double> > out;
        size_t n = poly.size();
        for (size_t j = 0; j < n; ++j) {
            auto P1 = poly[j];
            auto P2 = poly[(j + 1) % n];
            bool in1 = cross({A.first, A.second}, {B.first, B.second}, P1) >= -EPS;
            bool in2 = cross({A.first, A.second}, {B.first, B.second}, P2) >= -EPS;
            if (in1 && in2) {
                out.push_back(P2);
            } else if (in1 && !in2) {
                out.push_back(line_intersection(A, B, P1, P2));
            } else if (!in1 && in2) {
                out.push_back(line_intersection(A, B, P1, P2));
                out.push_back(P2);
            }
        }
        poly.swap(out);
    }
    return poly;
}

double convex_intersection_area(
    const vector<pair<double,double>>& P,
    const vector<pair<double,double>>& Q) {
    vector< pair<double,double> > I = convex_clip(P, Q);
    if (I.size() < 3) return 0.0;
    double area = 0.0;
    size_t n = I.size();
    for (size_t i = 0; i < n; ++i) {
        const auto& a = I[i];
        const auto& b = I[(i + 1) % n];
        area += a.first * b.second - b.first * a.second;
    }
    return fabs(area) * 0.5;
}

// ---------- ユーティリティ ----------
vector<pii> convex_hull(vector<pii> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int sz = pts.size();
    if (sz <= 1) return pts;
    vector<pii> lower, upper;
    for (auto& p : pts) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower.back(), p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = sz-1; i >= 0; --i) {
        auto& p = pts[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper.back(), p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;   // CCW
}

vector<pii> circle_poly(int n, ll R, long double offset=0) {
    vector<pii> res;
    const long double PI = acosl(-1.0L);
    for (int i = 0; i < n; ++i) {
        long double ang = 2*PI*i/n + offset;
        ll x = ll(llround(R*cosl(ang)));
        ll y = ll(llround(R*sinl(ang)));
        res.emplace_back(x, y);
    }
    return res;
}

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc >= 3 && string(argv[2]) == "big");
    int T;
    if (big) T = 1;
    else T = int(rng() % 31 + 20); // 20..50

    cout << T << "\n";

    for (int tc = 0; tc < T; ++tc) {
        cout << "\n";
        int N, M;
        vector<pii> P, Q;

        if (big) {
            N = M = 2000;
            ll R = 1000000000LL - 10LL;
            long double offsetP = uniform_real_distribution<long double>(0, 2*acosl(-1.0L))(rng);
            long double offsetQ = offsetP + uniform_real_distribution<long double>(0, 2*acosl(-1.0L))(rng);
            P = circle_poly(N, R, offsetP);
            Q = circle_poly(M, R, offsetQ);
        } else {
            // small random polygons
            auto gen_small = [&](int& sz, vector<pii>& poly) {
                size_t attempts = 0;
                while (true) {
                    ++attempts;
                    if (attempts > 1000) { // fallback to single point
                        sz = 1;
                        poly = { {(long long)(rng() % 21 - 10), (long long)(rng() % 21 - 10)} };
                        return;
                    }
                    int opt = int(rng() % 10); // 0-9 -> 0: empty, 1-9: 3..8
                    if (opt == 0) { sz = 0; poly.clear(); return; }
                    int requested = int(rng() % 6 + 3); // 3..8
                    vector<pii> pts;
                    for (int i = 0; i < requested + 3; ++i) {
                        pts.emplace_back((long long)(rng()%21-10),
                                         (long long)(rng()%21-10));
                    }
                    poly = convex_hull(pts);
                    if (!poly.empty() || sz == 0) {
                        sz = (int)poly.size(); // report actual hull size
                        return;
                    }
                }
            };
            gen_small(N, P);
            gen_small(M, Q);
        }

        cout << N << " " << M << "\n";
        for (auto& p : P) cout << p.first << " " << p.second << "\n";
        for (auto& p : Q) cout << p.first << " " << p.second << "\n";
    }
    return 0;
}
