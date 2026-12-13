// 3次元凸包を三角形面の集合で返す
struct ConvexHull3D {
    // oriented volume of tetrahedron (a,b,c,d)
    static inline __int128 orient(const array<long long,3> &a,
                                 const array<long long,3> &b,
                                 const array<long long,3> &c,
                                 const array<long long,3> &d) {
        __int128 x1 = b[0]-a[0], y1 = b[1]-a[1], z1 = b[2]-a[2];
        __int128 x2 = c[0]-a[0], y2 = c[1]-a[1], z2 = c[2]-a[2];
        __int128 x3 = d[0]-a[0], y3 = d[1]-a[1], z3 = d[2]-a[2];
        __int128 cx = y1*z2 - z1*y2;
        __int128 cy = z1*x2 - x1*z2;
        __int128 cz = x1*y2 - y1*x2;
        return cx*x3 + cy*y3 + cz*z3;
    }

    // 3点が同一直線上にあるか
    static inline bool collinear(const array<long long,3> &a,
                                 const array<long long,3> &b,
                                 const array<long long,3> &c) {
        __int128 x1 = b[0]-a[0], y1 = b[1]-a[1], z1 = b[2]-a[2];
        __int128 x2 = c[0]-a[0], y2 = c[1]-a[1], z2 = c[2]-a[2];
        __int128 cx = y1*z2 - z1*y2;
        __int128 cy = z1*x2 - x1*z2;
        __int128 cz = x1*y2 - y1*x2;
        return cx==0 && cy==0 && cz==0;
    }

    struct Face { int v[3]; };

    static vector<array<int,3>> convex_hull_3d(const vector<array<long long,3>>& ps) {
        int n = (int)ps.size();
        if (n < 4) return {};

        // --- build initial tetrahedron
        int i0 = 0, i1 = -1, i2 = -1, i3 = -1;
        for (int i = 1; i < n; ++i) if (ps[i] != ps[i0]) { i1 = i; break; }
        for (int i = 0; i < n; ++i)
            if (i != i0 && i != i1 && !collinear(ps[i0], ps[i1], ps[i])) { i2 = i; break; }
        for (int i = 0; i < n; ++i)
            if (i != i0 && i != i1 && i != i2 && orient(ps[i0], ps[i1], ps[i2], ps[i]) != 0)
                { i3 = i; break; }

        vector<Face> faces;
        auto add_face = [&](int a, int b, int c, int opp) {
            Face f{{a,b,c}};
            __int128 vol = orient(ps[a], ps[b], ps[c], ps[opp]);
            if (vol > 0) swap(f.v[1], f.v[2]);  // orient outward
            faces.push_back(f);
        };
        add_face(i0,i1,i2,i3);
        add_face(i0,i2,i3,i1);
        add_face(i0,i3,i1,i2);
        add_face(i1,i3,i2,i0);

        vector<char> on_hull(n, 0);
        on_hull[i0] = on_hull[i1] = on_hull[i2] = on_hull[i3] = 1;

        // --- incremental construction
        for (int pi = 0; pi < n; ++pi) {
            if (on_hull[pi]) continue;
            vector<int> vis;
            vis.reserve(faces.size());
            for (int fi = 0; fi < (int)faces.size(); ++fi) {
                const Face &f = faces[fi];
                if (orient(ps[f.v[0]], ps[f.v[1]], ps[f.v[2]], ps[pi]) > 0)
                    vis.push_back(fi);
            }
            if (vis.empty()) { on_hull[pi] = 1; continue; }

            unordered_map<unsigned long long, pair<int,int>> edge_map;
            edge_map.reserve(vis.size() * 3);
            auto proc_edge = [&](int u, int v) {
                unsigned long long key = ((unsigned long long)min(u, v) << 32) | (unsigned long long)max(u, v);
                auto it = edge_map.find(key);
                if (it == edge_map.end()) edge_map[key] = {u, v};
                else edge_map.erase(it);  // cancel interior edges
            };
            for (int idx : vis) {
                const Face &f = faces[idx];
                proc_edge(f.v[0], f.v[1]);
                proc_edge(f.v[1], f.v[2]);
                proc_edge(f.v[2], f.v[0]);
            }

            vector<Face> new_faces;
            new_faces.reserve(faces.size() - vis.size() + (int)edge_map.size());
            vector<char> keep(faces.size(), 1);
            for (int idx : vis) keep[idx] = 0;
            for (int i = 0; i < (int)faces.size(); ++i)
                if (keep[i]) new_faces.push_back(faces[i]);

            for (auto &kv : edge_map) {
                int u = kv.second.first, v = kv.second.second;
                __int128 vol = orient(ps[pi], ps[u], ps[v], ps[i0]);
                if (vol > 0) swap(u, v);  // orient outward using a known interior point
                new_faces.push_back(Face{{pi, u, v}});
            }

            faces.swap(new_faces);
            on_hull[pi] = 1;
        }

        vector<array<int,3>> res;
        res.reserve(faces.size());
        for (auto &f : faces) res.push_back({f.v[0], f.v[1], f.v[2]});
        return res;
    }
};
