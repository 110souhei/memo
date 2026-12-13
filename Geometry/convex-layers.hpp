// 2D 点の凸レイヤーを求める関数
struct ConvexLayer {
    // ポイント構造体（インデックス付き）
    struct Pt {
        ll x, y;
        int idx;
    };

    // 二次元ベクトルの外積 (a - o) × (b - o)
    static __int128 cross(const Pt& o, const Pt& a, const Pt& b) {
        return (__int128)(a.x - o.x) * (b.y - o.y)
             - (__int128)(a.y - o.y) * (b.x - o.x);
    }

    // 両端点と一致するかのチェック
    static bool on_segment(const Pt& a, const Pt& b, const Pt& q) {
        if (cross(a, b, q) != 0) return false;
        return (min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) &&
                min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y));
    }

    // 与えられた点集合の凸包（辺上に置かれた点は除外）
    static void monotone_chain(const vector<Pt>& pts_sorted,
                               vector<Pt>& hull) {
        vector<Pt> lower, upper;
        for (const Pt& p : pts_sorted) {
            while (lower.size() >= 2 &&
                   cross(lower[lower.size() - 2],
                         lower[lower.size() - 1], p) <= 0)
                lower.pop_back();
            lower.push_back(p);
        }
        for (int i = (int)pts_sorted.size() - 1; i >= 0; --i) {
            const Pt& p = pts_sorted[i];
            while (upper.size() >= 2 &&
                   cross(upper[upper.size() - 2],
                         upper[upper.size() - 1], p) <= 0)
                upper.pop_back();
            upper.push_back(p);
        }
        hull = lower;
        for (size_t i = 1; i + 1 < upper.size(); ++i)
            hull.push_back(upper[i]);
    }

    // 主関数
    static vector<int> convex_layers(const vector<pair<ll, ll>>& pts) {
        int n = (int)pts.size();
        vector<int> ans(n, 0);

        vector<Pt> rem;
        rem.reserve(n);
        for (int i = 0; i < n; ++i)
            rem.push_back({pts[i].first, pts[i].second, i});

        int layer = 0;
        while (!rem.empty()) {
            ++layer;

            // 1. ソート（x, then y）
            vector<Pt> sorted = rem;
            sort(sorted.begin(), sorted.end(),
                 [](const Pt& a, const Pt& b) {
                     if (a.x != b.x) return a.x < b.x;
                     return a.y < b.y;
                 });

            // 2. 凸包を求める
            vector<Pt> hull;
            monotone_chain(sorted, hull);
            if (hull.size() <= 2) {
                for (const Pt& p : rem)
                    ans[p.idx] = layer;
                break;
            }

            // 3. 現レイヤーに属する点を決定
            vector<Pt> next_rem;
            next_rem.reserve(rem.size());

            for (const Pt& p : rem) {
                bool on = false;
                // a) hull の頂点と同一か
                for (const Pt& hv : hull)
                    if (p.x == hv.x && p.y == hv.y) {
                        on = true;
                        break;
                    }
                if (!on) {
                    // b) hull の辺上にあるか
                    for (size_t i = 0; i < hull.size(); ++i) {
                        const Pt& a = hull[i];
                        const Pt& b = hull[(i + 1) % hull.size()];
                        if (on_segment(a, b, p)) {
                            on = true;
                            break;
                        }
                    }
                }
                if (on) {
                    ans[p.idx] = layer;
                } else {
                    next_rem.push_back(p);
                }
            }
            rem.swap(next_rem);
        }
        return ans;
    }
};
