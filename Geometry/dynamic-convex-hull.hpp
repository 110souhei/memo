// 2D 点の増分凸包を map で O(logN) で管理するクラス
struct DynamicHull {
    map<ll,ll> upper;   // 左から右へ昇順
    map<ll,ll> lower;   // 左から右へ昇順

    // クロス積（整数128bit）
    static inline __int128 cross(const P& o, const P& a, const P& b) {
        return (__int128)(a.first - o.first) * (b.second - o.second)
             - (__int128)(a.second - o.second) * (b.first - o.first);
    }

    // 線分上にあるか判定
    static inline bool on_seg(const P& a, const P& b, const P& q) {
        return min(a.first, b.first) <= q.first && q.first <= max(a.first, b.first) &&
               min(a.second, b.second) <= q.second && q.second <= max(a.second, b.second) &&
               cross(a, b, q) == 0;
    }

    // 右側の調整（upper）：上側の凸包を維持
    void adjust_upper(map<ll,ll>::iterator it) {
        // 左側の点削除
        while (it != upper.begin()) {
            auto prev_it = std::prev(it);
            if (prev_it == upper.begin()) break;
            auto prevprev_it = std::prev(prev_it);
            if (cross({prevprev_it->first, prevprev_it->second},
                      {prev_it->first,    prev_it->second},
                      {it->first,         it->second}) <= 0) {
                upper.erase(prev_it);
                it = prevprev_it;
            } else break;
        }
        // 右側の点削除
        while (std::next(it) != upper.end()) {
            auto nxt = std::next(it);
            auto nxt2 = std::next(nxt);
            if (nxt2 == upper.end()) break;
            if (cross({it->first,    it->second},
                      {nxt->first,  nxt->second},
                      {nxt2->first, nxt2->second}) <= 0) {
                upper.erase(nxt);
            } else break;
        }
    }

    // 左側の調整（lower）：下側の凸包を維持
    void adjust_lower(map<ll,ll>::iterator it) {
        // 左側の点削除
        while (it != lower.begin()) {
            auto prev_it = std::prev(it);
            if (prev_it == lower.begin()) break;
            auto prevprev_it = std::prev(prev_it);
            if (cross({prevprev_it->first, prevprev_it->second},
                      {prev_it->first,    prev_it->second},
                      {it->first,         it->second}) >= 0) {
                lower.erase(prev_it);
                it = prevprev_it;
            } else break;
        }
        // 右側の点削除
        while (std::next(it) != lower.end()) {
            auto nxt = std::next(it);
            auto nxt2 = std::next(nxt);
            if (nxt2 == lower.end()) break;
            if (cross({it->first,    it->second},
                      {nxt->first,  nxt->second},
                      {nxt2->first, nxt2->second}) >= 0) {
                lower.erase(nxt);
            } else break;
        }
    }

public:
    DynamicHull() {}

    void insert(long long x, long long y) {
        // Upper hull
        {
            auto it = upper.find(x);
            if (it != upper.end()) {
                if (it->second >= y) {
                    // existing point is higher or equal; upper hull unchanged
                } else {
                    upper.erase(it);
                    upper.emplace(x, y);
                    auto cur = upper.find(x);
                    adjust_upper(cur);
                }
            } else {
                upper.emplace(x, y);
                auto cur = upper.find(x);
                adjust_upper(cur);
            }
        }
        // Lower hull
        {
            auto it = lower.find(x);
            if (it != lower.end()) {
                if (it->second <= y) {
                    // existing point is lower or equal; lower hull unchanged
                } else {
                    lower.erase(it);
                    lower.emplace(x, y);
                    auto cur = lower.find(x);
                    adjust_lower(cur);
                }
            } else {
                lower.emplace(x, y);
                auto cur = lower.find(x);
                adjust_lower(cur);
            }
        }
    }

    int size() const {
        if (upper.empty() && lower.empty()) return 0;
        int usz = (int)upper.size();
        int lsz = (int)lower.size();
        if (usz == 1 && lsz == 1) {
            if (upper.begin()->first == lower.begin()->first &&
                upper.begin()->second == lower.begin()->second) return 1;
            else return 2;
        }
        int res = usz + lsz;
        // subtract duplicate end points
        if (upper.begin()->first == lower.begin()->first &&
            upper.begin()->second == lower.begin()->second) res--;
        if (upper.rbegin()->first == lower.rbegin()->first &&
            upper.rbegin()->second == lower.rbegin()->second) res--;
        return res;
    }

    int contains(long long x, long long y) const {
        int sz = size();
        if (sz == 0) return 0;
        P qp{x, y};

        // Point or segment case
        if (sz == 1) {
            auto p = upper.begin();
            return (p->first == x && p->second == y) ? 1 : 0;
        }
        if (sz == 2) {
            // obtain two distinct vertices
            P a{upper.begin()->first, upper.begin()->second};
            P b{upper.rbegin()->first, upper.rbegin()->second};
            if (a == b) {
                // fallback to lower hull's rightmost
                auto it = lower.rbegin();
                b = P{it->first, it->second};
            }
            if (on_seg(a, b, qp)) return 1;
            return 0;
        }

        // 3 or more vertices
        long long xmin = min(upper.begin()->first, lower.begin()->first);
        long long xmax = max(upper.rbegin()->first, lower.rbegin()->first);
        if (x < xmin || x > xmax) return 0;

        // Upper hull check
        auto it_u = upper.lower_bound(x);
        P al, bl;
        if (it_u != upper.end() && it_u->first == x) {
            al = bl = {it_u->first, it_u->second};
        } else {
            auto r = it_u;
            auto l = std::prev(it_u);
            al = {l->first, l->second};
            bl = {r->first, r->second};
        }
        __int128 up_c = cross(al, bl, qp);
        bool on_up = up_c == 0;
        bool under_or_on = up_c <= 0;

        // Lower hull check
        auto it_l = lower.lower_bound(x);
        P al2, bl2;
        if (it_l != lower.end() && it_l->first == x) {
            al2 = bl2 = {it_l->first, it_l->second};
        } else {
            auto r = it_l;
            auto l = std::prev(it_l);
            al2 = {l->first, l->second};
            bl2 = {r->first, r->second};
        }
        __int128 lo_c = cross(al2, bl2, qp);
        bool on_lo = lo_c == 0;
        bool over_or_on = lo_c >= 0;

        if (under_or_on && over_or_on) {
            if (on_up || on_lo) return 1;
            return 2;
        }
        return 0;
    }
};
