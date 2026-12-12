// (a - o) と (b - o) の外積。座標の絶対値が 10^9 以下なら long long に収まる
long long cross_ll(const pair<long long, long long>& o, const pair<long long, long long>& a, const pair<long long, long long>& b) {
    return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first);
}

// p が線分 ab 上 (端点を含む) にあるか
bool on_segment(const pair<long long, long long>& a, const pair<long long, long long>& b, const pair<long long, long long>& p) {
    return cross_ll(a, b, p) == 0 && min(a.first, b.first) <= p.first && p.first <= max(a.first, b.first)
        && min(a.second, b.second) <= p.second && p.second <= max(a.second, b.second);
}

long long signed_area2(const vector<pair<long long, long long>>& ps) {
    // 途中の和は溢れうるので unsigned で足す (最後の値が long long に収まれば正しい)
    unsigned long long s = 0;
    int n = ps.size();
    for (int i = 0; i < n; i++) {
        auto& a = ps[i];
        auto& b = ps[(i + 1) % n];
        s += (unsigned long long)a.first * b.second - (unsigned long long)a.second * b.first;
    }
    return (long long)s;
}

// 0: 外部, 1: 境界上, 2: 内部
int point_in_polygon(const vector<pair<long long, long long>>& ps, const pair<long long, long long>& p) {
    int n = ps.size();
    bool in = false;
    for (int i = 0; i < n; i++) {
        auto a = ps[i], b = ps[(i + 1) % n];
        if (on_segment(a, b, p)) return 1;
        if (a.second > b.second) swap(a, b);
        // p から右へ伸ばした半直線と交わる辺を数える (辺の y は半開区間 [a.y, b.y) で見る)
        if (a.second <= p.second && p.second < b.second && cross_ll(p, a, b) > 0) in = !in;
    }
    return in ? 2 : 0;
}

// ps は反時計回りの凸多角形 (隣り合う 3 頂点が一直線上にない)。1 点・2 点 (線分) でもよい
int point_in_convex_polygon(const vector<pair<long long, long long>>& ps, const pair<long long, long long>& p) {
    int n = ps.size();
    if (n == 1) return ps[0] == p ? 1 : 0;
    if (n == 2) return on_segment(ps[0], ps[1], p) ? 1 : 0;
    long long c1 = cross_ll(ps[0], ps[1], p), c2 = cross_ll(ps[0], ps[n - 1], p);
    if (c1 < 0 || c2 > 0) return 0;
    // ps[0] から見て p が ps[l] と ps[l + 1] の間 (三角形 ps[0], ps[l], ps[l + 1] の角) にある l を探す
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        (cross_ll(ps[0], ps[m], p) >= 0 ? l : r) = m;
    }
    long long c = cross_ll(ps[l], ps[l + 1], p);
    if (c < 0) return 0;
    if (c == 0 || (l == 1 && c1 == 0) || (l == n - 2 && c2 == 0)) return 1;
    return 2;
}

// 線分 ab と線分 cd が共有点を持つか (端点で接する・重なる場合も true)。a == b などの 1 点でもよい
bool segments_intersect(const pair<long long, long long>& a, const pair<long long, long long>& b, const pair<long long, long long>& c, const pair<long long, long long>& d) {
    auto sgn = [](long long x) { return (x > 0) - (x < 0); };
    int s1 = sgn(cross_ll(a, b, c)), s2 = sgn(cross_ll(a, b, d));
    int s3 = sgn(cross_ll(c, d, a)), s4 = sgn(cross_ll(c, d, b));
    if (s1 == 0 && s2 == 0 && s3 == 0 && s4 == 0) {
        // 4 点が一直線上: x と y の区間がどちらも重なるか
        return max(min(a.first, b.first), min(c.first, d.first)) <= min(max(a.first, b.first), max(c.first, d.first))
            && max(min(a.second, b.second), min(c.second, d.second)) <= min(max(a.second, b.second), max(c.second, d.second));
    }
    return s1 * s2 <= 0 && s3 * s4 <= 0;
}

// 単純多角形 (頂点 3 個以上) の {内部の格子点の数, 境界上の格子点の数}。Pick の定理 S = I + B / 2 - 1
pair<long long, long long> lattice_points(const vector<pair<long long, long long>>& ps) {
    int n = ps.size();
    long long b = 0;
    for (int i = 0; i < n; i++) {
        auto& p = ps[i];
        auto& q = ps[(i + 1) % n];
        b += gcd(abs(p.first - q.first), abs(p.second - q.second));
    }
    long long s = abs(signed_area2(ps));
    return {(s - b + 2) / 2, b};
}
