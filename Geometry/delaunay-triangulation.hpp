// 2D Delaunay 三角剖分 – Bowyer–Watson O(N^2) 実装
struct Delaunay {
    // 3点の外積: >0なら CCW
    static inline __int128 cross(const pair<ll,ll>& a,
                                 const pair<ll,ll>& b,
                                 const pair<ll,ll>& c) {
        return (__int128)(b.first - a.first) * (c.second - a.second)
             - (__int128)(b.second - a.second) * (c.first - a.first);
    }

    // 点 p が三角形 (a,b,c) の円周内にあるか
    // 入力三角形は CCW であると仮定
    static inline bool incircle(const pair<ll,ll>& a,
                                const pair<ll,ll>& b,
                                const pair<ll,ll>& c,
                                const pair<ll,ll>& p) {
        auto A = a, B = b, C = c;
        if (cross(A,B,C) < 0) swap(B,C); // 逆順の場合は反転して CCW に

        __int128 ax = A.first  - p.first;
        __int128 ay = A.second - p.second;
        __int128 bx = B.first  - p.first;
        __int128 by = B.second - p.second;
        __int128 cx = C.first  - p.first;
        __int128 cy = C.second - p.second;

        __int128 a_sq = ax*ax + ay*ay;
        __int128 b_sq = bx*bx + by*by;
        __int128 c_sq = cx*cx + cy*cy;

        __int128 det =
            ax * (by * c_sq - cy * b_sq)
          - ay * (bx * c_sq - cx * b_sq)
          + a_sq * (bx * cy - cx * by);

        return det > 0;           // p が円内にある
    }

    // -----------------------------------------------
    // public API
    // -----------------------------------------------
    static vector<array<int,3>> delaunay(const vector<pair<ll,ll>>& ps) {
        int n0 = ps.size();
        if (n0 < 3) return {};

        const ll SUPER = 400'000'000LL;
        vector<pair<ll,ll>> pts = ps;
        // super triangle (CCW)
        pts.push_back({-SUPER, -SUPER});          // id n0
        pts.push_back({3*SUPER, -SUPER});        // id n0+1
        pts.push_back({-SUPER, 3*SUPER});        // id n0+2
        int super0 = n0, super1 = n0+1, super2 = n0+2;

        vector<array<int,3>> tri;
        tri.push_back({super0, super1, super2}); // initial triangle

        for (int idx = 0; idx < n0; ++idx) {
            auto& p = pts[idx];

            // 1. find bad triangles
            vector<bool> bad(tri.size(), false);
            vector<pair<int,int>> bad_edges;
            int bad_cnt = 0;

            for (size_t i = 0; i < tri.size(); ++i) {
                const auto& t = tri[i];
                if (incircle(pts[t[0]], pts[t[1]], pts[t[2]], p)) {
                    bad[i] = true;
                    ++bad_cnt;
                    bad_edges.emplace_back(min(t[0],t[1]), max(t[0],t[1]));
                    bad_edges.emplace_back(min(t[1],t[2]), max(t[1],t[2]));
                    bad_edges.emplace_back(min(t[2],t[0]), max(t[2],t[0]));
                }
            }

            // 2. boundary edges = edges that appear once
            sort(bad_edges.begin(), bad_edges.end());
            vector<pair<int,int>> boundary;
            for (size_t i = 0; i < bad_edges.size(); ) {
                size_t j = i;
                while (j < bad_edges.size() && bad_edges[j] == bad_edges[i]) ++j;
                if (j - i == 1) boundary.push_back(bad_edges[i]);
                i = j;
            }

            // 3. create new triangles with the new point
            vector<array<int,3>> new_tri;
            new_tri.reserve(boundary.size());
            for (auto e : boundary) {
                int u = e.first, v = e.second;
                // orientation: ensure CCW order (u,v,idx)
                if (cross(pts[u], pts[v], p) < 0) swap(u, v);
                new_tri.push_back({u, v, idx});
            }

            // 4. rebuild triangle list
            vector<array<int,3>> updated;
            updated.reserve(tri.size() - bad_cnt + new_tri.size());
            for (size_t i = 0; i < tri.size(); ++i)
                if (!bad[i]) updated.push_back(tri[i]);
            for (auto& t : new_tri) updated.push_back(t);
            tri.swap(updated);
        }

        // 5. remove triangles that contain super vertices
        vector<array<int,3>> res;
        for (auto& t : tri) {
            if (t[0] >= n0 || t[1] >= n0 || t[2] >= n0) continue;
            array<int,3> x = t;
            sort(x.begin(), x.end());
            res.push_back(x);
        }

        sort(res.begin(), res.end(), [](const array<int,3>& a,
                                       const array<int,3>& b){
            if (a[0]!=b[0]) return a[0]<b[0];
            if (a[1]!=b[1]) return a[1]<b[1];
            return a[2]<b[2];
        });

        return res;
    }
};
