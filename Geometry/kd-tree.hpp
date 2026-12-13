// 2次元静的KD木を構築し、最近距離と矩形内点数を取得するクラス
struct KDTree {
    struct Node {
        ll x, y;              // 点の座標
        int left, right;      // 子ノード
        ll xmin, xmax, ymin, ymax; // 部分木のバウンディングボックス
        int sz;               // 部分木に含まれる点数
    };
    vector<Node> nodes;
    int root;
    long long best_dist; // nearest検索の現在最小距離

    explicit KDTree(const vector<pair<ll,ll>>& pts) {
        vector<pair<ll,ll>> v = pts;
        root = build(v, 0, (int)v.size(), 0);
    }

    // --------------------------------------------------------------------
    // 最近距離（最小二乗距離）
    // --------------------------------------------------------------------
    long long nearest(long long x, long long y) {
        best_dist = LLONG_MAX;
        nearest_rec(root, x, y);
        return best_dist;
    }

    // --------------------------------------------------------------------
    // 矩形内点数（区間 [x1,x2] × [y1,y2] で境界を含む）
    // --------------------------------------------------------------------
    int count_rect(long long x1, long long x2, long long y1, long long y2) {
        return count_rec(root, x1, x2, y1, y2);
    }

private:
    // --------------------------------------------------------------------
    // ビルド
    // --------------------------------------------------------------------
    int build(vector<pair<ll,ll>>& v, int l, int r, int depth) {
        if (l >= r) return -1;
        int m = (l + r) >> 1;
        if (depth % 2 == 0) {
            nth_element(v.begin() + l, v.begin() + m, v.begin() + r,
                        [&](const auto& a, const auto& b) { return a.first < b.first; });
        } else {
            nth_element(v.begin() + l, v.begin() + m, v.begin() + r,
                        [&](const auto& a, const auto& b) { return a.second < b.second; });
        }
        int left  = build(v, l, m, depth + 1);
        int right = build(v, m + 1, r, depth + 1);

        Node nd;
        nd.x = v[m].first;
        nd.y = v[m].second;
        nd.left = left;
        nd.right = right;

        ll minx = nd.x, maxx = nd.x, miny = nd.y, maxy = nd.y;
        int sz = 1;
        if (left != -1) {
            const Node &L = nodes[left];
            minx = min(minx, L.xmin);
            maxx = max(maxx, L.xmax);
            miny = min(miny, L.ymin);
            maxy = max(maxy, L.ymax);
            sz += L.sz;
        }
        if (right != -1) {
            const Node &R = nodes[right];
            minx = min(minx, R.xmin);
            maxx = max(maxx, R.xmax);
            miny = min(miny, R.ymin);
            maxy = max(maxy, R.ymax);
            sz += R.sz;
        }
        nd.xmin = minx; nd.xmax = maxx;
        nd.ymin = miny; nd.ymax = maxy;
        nd.sz = sz;

        nodes.push_back(nd);
        return (int)nodes.size() - 1;
    }

    // --------------------------------------------------------------------
    // 二乗距離
    // --------------------------------------------------------------------
    inline long long dist_sq(long long a, long long b) const { return a * a + b * b; }

    // --------------------------------------------------------------------
    // ボックスから点への最小二乗距離（ノードインデックス）
    // --------------------------------------------------------------------
    inline long long box_dist_sq(int idx, long long qx, long long qy) const {
        const Node& nd = nodes[idx];
        long long dx = 0, dy = 0;
        if (qx < nd.xmin) dx = nd.xmin - qx;
        else if (qx > nd.xmax) dx = qx - nd.xmax;
        if (qy < nd.ymin) dy = nd.ymin - qy;
        else if (qy > nd.ymax) dy = qy - nd.ymax;
        return dx * dx + dy * dy;
    }

    // --------------------------------------------------------------------
    // 最近距離探索（再帰）
    // --------------------------------------------------------------------
    void nearest_rec(int idx, long long qx, long long qy) {
        if (idx == -1) return;
        const Node& nd = nodes[idx];
        long long d = dist_sq(qx - nd.x, qy - nd.y);
        if (d < best_dist) best_dist = d;

        long long dl = LLONG_MAX, dr = LLONG_MAX;
        if (nd.left != -1) dl = box_dist_sq(nd.left, qx, qy);
        if (nd.right != -1) dr = box_dist_sq(nd.right, qx, qy);

        if (dl < dr) {
            if (dl < best_dist) nearest_rec(nd.left, qx, qy);
            if (dr < best_dist) nearest_rec(nd.right, qx, qy);
        } else {
            if (dr < best_dist) nearest_rec(nd.right, qx, qy);
            if (dl < best_dist) nearest_rec(nd.left, qx, qy);
        }
    }

    // --------------------------------------------------------------------
    // 矩形内点数探索（再帰）
    // --------------------------------------------------------------------
    int count_rec(int idx, long long x1, long long x2, long long y1, long long y2) {
        if (idx == -1) return 0;
        const Node& nd = nodes[idx];
        if (nd.xmax < x1 || nd.xmin > x2 || nd.ymax < y1 || nd.ymin > y2) return 0;
        if (x1 <= nd.xmin && nd.xmax <= x2 && y1 <= nd.ymin && nd.ymax <= y2) return nd.sz;

        int cnt = 0;
        if (nd.x >= x1 && nd.x <= x2 && nd.y >= y1 && nd.y <= y2) ++cnt;
        cnt += count_rec(nd.left, x1, x2, y1, y2);
        cnt += count_rec(nd.right, x1, x2, y1, y2);
        return cnt;
    }
};
