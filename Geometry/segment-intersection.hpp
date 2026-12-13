// 2D 線分の交差判定 (Shamos-Hoey スイープ)
// 任意の 2 座標区間 [l,r) の線分集合に対し、いずれかが交差するか O(N log N)
// 記録済みイベント: 挿入 0, 削除 1（同 x では挿入が先）
/// 使い方: any_segments_intersect(segs) → true/false
/// 参照: https://cp-algorithms.com/geometry/intersecting_segments.html

static const vector<array<ll,4>>* g_segs_ptr = nullptr;
static ll g_cur_x = 0;

// y を (numer, denom) で表す。denom>0.
static pair<__int128,__int128> y_num_den(const array<ll,4>& seg, ll x) {
    // seg[0], seg[1] = 左端
    // seg[2], seg[3] = 右端（右 x > 左 x か、同 x なら下位 y が左端）
    if (seg[0] == seg[2]) {  // 垂直
        return {(__int128)seg[1], (__int128)1};
    } else {
        __int128 denom = (__int128)(seg[2] - seg[0]);          // >0
        __int128 numer = (__int128)seg[1] * denom
                       + (__int128)(seg[3] - seg[1]) * (x - seg[0]);
        return {numer, denom};
    }
}

// 順序比較用。
struct SegCmp {
    bool operator()(int a, int b) const {
        const auto &s1 = (*g_segs_ptr)[a];
        const auto &s2 = (*g_segs_ptr)[b];
        auto [n1,d1] = y_num_den(s1, g_cur_x);
        auto [n2,d2] = y_num_den(s2, g_cur_x);
        __int128 left  = n1 * d2;
        __int128 right = n2 * d1;
        if (left != right) return left < right;
        return a < b;            // break ties deterministically
    }
};

// 交差判定
static __int128 cross(ll x1,ll y1,ll x2,ll y2,ll x3,ll y3) {
    return (__int128)(x2 - x1) * (y3 - y1)
         - (__int128)(y2 - y1) * (x3 - x1);
}
static bool on_seg(ll ax,ll ay,ll bx,ll by,ll cx,ll cy) {
    return min(ax,bx) <= cx && cx <= max(ax,bx) &&
           min(ay,by) <= cy && cy <= max(ay,by);
}
static bool seg_intersect(const array<ll,4>& a, const array<ll,4>& b) {
    __int128 d1 = cross(a[0],a[1],a[2],a[3],b[0],b[1]);
    __int128 d2 = cross(a[0],a[1],a[2],a[3],b[2],b[3]);
    __int128 d3 = cross(b[0],b[1],b[2],b[3],a[0],a[1]);
    __int128 d4 = cross(b[0],b[1],b[2],b[3],a[2],a[3]);

    // Collinear cases
    if (d1 == 0 && on_seg(a[0],a[1],a[2],a[3],b[0],b[1])) return true;
    if (d2 == 0 && on_seg(a[0],a[1],a[2],a[3],b[2],b[3])) return true;
    if (d3 == 0 && on_seg(b[0],b[1],b[2],b[3],a[0],a[1])) return true;
    if (d4 == 0 && on_seg(b[0],b[1],b[2],b[3],a[2],a[3])) return true;

    // Proper intersection
    return ( (d1 > 0) != (d2 > 0) ) && ( (d3 > 0) != (d4 > 0) );
}

// 主関数
bool any_segments_intersect(const vector<array<ll,4>>& segs_input) {
    size_t N = segs_input.size();
    if (N <= 1) return false;

    // 先に入力を左→右方向に整形
    vector<array<ll,4>> segs = segs_input;
    for (auto &s : segs) {
        if (s[0] > s[2] || (s[0] == s[2] && s[1] > s[3])) {
            swap(s[0], s[2]); swap(s[1], s[3]);
        }
    }

    // イベント構築
    struct Event{ ll x; int type; int idx; }; // 0:insert,1:erase
    vector<Event> ev;
    ev.reserve(2*N);
    for (int i=0;i<(int)N;i++){
        ev.push_back({segs[i][0], 0, i}); // insert
        ev.push_back({segs[i][2], 1, i}); // erase
    }
    sort(ev.begin(), ev.end(), [](const Event& a, const Event& b){
        if (a.x != b.x) return a.x < b.x;
        return a.type < b.type;    // insert before erase at same x
    });

    g_segs_ptr = &segs;

    std::set<int, SegCmp> cur;   // 活動中の線分

    for (const auto &e : ev) {
        g_cur_x = e.x;
        int id = e.idx;
        if (e.type == 0) { // insert
            auto it = cur.emplace(id).first;
            if (it != cur.begin()) {
                auto itprev = it; --itprev;
                if (seg_intersect(segs[*itprev], segs[id])) return true;
            }
            auto itnext = it; ++itnext;
            if (itnext != cur.end()) {
                if (seg_intersect(segs[id], segs[*itnext])) return true;
            }
        } else { // erase
            auto it = cur.find(id);
            if (it == cur.end()) continue; // 例外でも安全
            auto itprev = it;
            bool hasPrev = (it != cur.begin());
            if (hasPrev) --itprev;
            auto itnext = next(it);
            bool hasNext = (itnext != cur.end());

            if (hasPrev && hasNext) {
                if (seg_intersect(segs[*itprev], segs[*itnext])) return true;
            }
            cur.erase(it);
        }
    }
    return false;
}
