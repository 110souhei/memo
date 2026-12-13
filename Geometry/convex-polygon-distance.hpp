// 2 つの凸多角形の最小距離を O(N+M) で計算する
struct ConvexPolygonDistance {
    // ベクトルのクロス（符号付き）
    static inline __int128 cross(const P& a, const P& b) {
        return (__int128)a.first * b.second - (__int128)a.second * b.first;
    }
    // ベクトルの減算
    static inline P sub(const P& a, const P& b) { return {a.first - b.first, a.second - b.second}; }

    // origin が凸多角形（順序 CCW）内か境界かを判定 (外なら false)
    static bool contains_origin(const vector<P>& poly) {
        int n = poly.size();
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            P e = sub(poly[j], poly[i]);
            __int128 cr = cross(e, {-poly[i].first, -poly[i].second});
            if (cr < 0) return false; // exterior
        }
        return true;
    }

    // 原点から線分 AB への距離
    static long double dist_origin_to_segment(const P& a, const P& b) {
        P ab = sub(b, a);
        long double dx = ab.first, dy = ab.second;
        long double len2 = dx * dx + dy * dy;
        long double t = -(a.first * dx + a.second * dy) / len2;
        if (t < 0) {
            return sqrt((long double)a.first * a.first + (long double)a.second * a.second);
        } else if (t > 1) {
            return sqrt((long double)b.first * b.first + (long double)b.second * b.second);
        } else {
            long double cross_val = fabsl((long double)a.first * dy - (long double)a.second * dx);
            long double len = sqrt(len2);
            return cross_val / len;
        }
    }

    // 主関数
    static double convex_polygon_distance(const vector<P>& polyP, const vector<P>& polyQ) {
        int n = polyP.size(), m = polyQ.size();
        // Edge vectors of P
        vector<P> eP(n), eQ(m);
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            eP[i] = sub(polyP[j], polyP[i]);
        }
        for (int i = 0; i < m; ++i) {
            int j = (i + 1) % m;
            eQ[i] = sub(polyQ[j], polyQ[i]);
        }

        // Find starting vertex with smallest (y, x) for P and Q
        int idxP = 0, idxQ = 0;
        for (int i = 1; i < n; ++i)
            if (polyP[i].second < polyP[idxP].second ||
                (polyP[i].second == polyP[idxP].second && polyP[i].first < polyP[idxP].first))
                idxP = i;
        // BUG FIX: choose vertex of Q with largest y, then largest x, i.e., smallest in -Q
        for (int i = 1; i < m; ++i) {
            if (polyQ[i].second > polyQ[idxQ].second ||
                (polyQ[i].second == polyQ[idxQ].second && polyQ[i].first > polyQ[idxQ].first))
                idxQ = i;
        }

        // Rotate edges
        vector<P> eProt(n), eQrot(m);
        for (int i = 0; i < n; ++i) eProt[i] = eP[(idxP + i) % n];
        for (int i = 0; i < m; ++i) eQrot[i] = eQ[(idxQ + i) % m];

        // Negate edges of Q for Minkowski sum
        vector<P> eQneg(m);
        for (int i = 0; i < m; ++i) eQneg[i] = {-eQrot[i].first, -eQrot[i].second};

        // Determine starting vertices after rotation
        P startP = polyP[idxP];
        P startQ = polyQ[idxQ];

        // Construct Minkowski sum polygon vertices
        vector<P> mp;
        mp.reserve(n + m + 1);
        P cur = {startP.first - startQ.first, startP.second - startQ.second};
        mp.push_back(cur);
        int i = 0, j = 0;
        while (i < n || j < m) {
            if (i == n) {
                cur.first += eQneg[j].first;
                cur.second += eQneg[j].second;
                mp.push_back(cur);
                ++j;
            } else if (j == m) {
                cur.first += eProt[i].first;
                cur.second += eProt[i].second;
                mp.push_back(cur);
                ++i;
            } else {
                __int128 cr = cross(eProt[i], eQneg[j]);
                if (cr > 0) {
                    cur.first += eProt[i].first;
                    cur.second += eProt[i].second;
                    mp.push_back(cur);
                    ++i;
                } else if (cr < 0) {
                    cur.first += eQneg[j].first;
                    cur.second += eQneg[j].second;
                    mp.push_back(cur);
                    ++j;
                } else { // equal angle
                    cur.first += eProt[i].first;
                    cur.second += eProt[i].second;
                    mp.push_back(cur);
                    ++i;
                    cur.first += eQneg[j].first;
                    cur.second += eQneg[j].second;
                    mp.push_back(cur);
                    ++j;
                }
            }
        }

        // Check if origin is inside or on boundary
        if (contains_origin(mp)) return 0.0;

        // Compute minimal distance from origin to polygon edges
        long double best = numeric_limits<long double>::infinity();
        int sz = mp.size();
        for (int k = 0; k < sz; ++k) {
            int l = (k + 1) % sz;
            long double d = dist_origin_to_segment(mp[k], mp[l]);
            if (d < best) best = d;
        }
        return (double)best;
    }
};
