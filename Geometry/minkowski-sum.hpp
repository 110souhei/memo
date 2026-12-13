// 2D 凸多角形の Minkowski 合成を O(N+M) で計算する関数
struct MinkowskiSum {
    // 低い (y) で左（x）を優先した頂点から順に並べる
    static void rotate_to_lowest_leftmost(vector<pair<ll,ll>>& V) {
        int n = (int)V.size();
        if (n <= 1) return;
        int idx = 0;
        for (int i = 1; i < n; ++i) {
            if (V[i].second < V[idx].second ||
               (V[i].second == V[idx].second && V[i].first < V[idx].first))
                idx = i;
        }
        if (idx == 0) return;
        vector<pair<ll,ll>> tmp;
        tmp.reserve(n);
        tmp.insert(tmp.end(), V.begin()+idx, V.end());
        tmp.insert(tmp.end(), V.begin(), V.begin()+idx);
        V.swap(tmp);
    }

    // ベクトルの 2 次元外積
    static __int128 cross_vec(const pair<ll,ll>& a, const pair<ll,ll>& b) {
        return (__int128)a.first * b.second - (__int128)a.second * b.first;
    }

    // Minkowski sum of two strictly convex CCW polygons
    // P, Q: CCW, at least 3 vertices, no collinear points
    // Returns CCW polygon, starting at lowest-leftmost vertex, no collinear vertices
    static vector<pair<ll,ll>> minkowski_sum(vector<pair<ll,ll>> P, vector<pair<ll,ll>> Q) {
        int n = (int)P.size(), m = (int)Q.size();
        // Ensure order starts at lowest-leftmost vertex
        rotate_to_lowest_leftmost(P);
        rotate_to_lowest_leftmost(Q);

        // Edge vectors
        vector<pair<ll,ll>> eP, eQ;
        eP.reserve(n);
        eQ.reserve(m);
        for (int i = 0; i < n; ++i) {
            int ni = (i + 1) % n;
            eP.push_back({P[ni].first - P[i].first, P[ni].second - P[i].second});
        }
        for (int i = 0; i < m; ++i) {
            int ni = (i + 1) % m;
            eQ.push_back({Q[ni].first - Q[i].first, Q[ni].second - Q[i].second});
        }

        // Merge edge vectors by angle
        vector<pair<ll,ll>> merged;
        merged.reserve(n + m);
        int i = 0, j = 0;
        while (i < n || j < m) {
            if (i == n) {
                merged.push_back(eQ[j++]);
            } else if (j == m) {
                merged.push_back(eP[i++]);
            } else {
                __int128 cr = cross_vec(eP[i], eQ[j]);
                if (cr > 0) {
                    merged.push_back(eP[i++]);
                } else if (cr < 0) {
                    merged.push_back(eQ[j++]);
                } else { // parallel, merge
                    pair<ll,ll> combined{eP[i].first + eQ[j].first,
                                        eP[i].second + eQ[j].second};
                    if (combined.first != 0 || combined.second != 0)
                        merged.push_back(combined);
                    ++i; ++j;
                }
            }
        }

        // Construct vertices
        vector<pair<ll,ll>> res;
        if (merged.empty()) return res; // should not happen
        ll cx = P[0].first + Q[0].first;
        ll cy = P[0].second + Q[0].second;
        res.emplace_back(cx, cy);
        for (auto &e : merged) {
            cx += e.first;
            cy += e.second;
            res.emplace_back(cx, cy);
        }
        // last point equals first; remove duplicate
        if (!res.empty() && res.front() == res.back())
            res.pop_back();

        // Rotate result to lowest-leftmost vertex (safety)
        rotate_to_lowest_leftmost(res);
        return res;
    }
};

// 仕様どおりの自由関数
vector<pair<ll, ll>> minkowski_sum(vector<pair<ll, ll>> P, vector<pair<ll, ll>> Q) {
    return MinkowskiSum::minkowski_sum(move(P), move(Q));
}
