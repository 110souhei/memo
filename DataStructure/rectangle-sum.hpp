// オフライン静的矩形和を求める関数

// Fenwick Tree (BIT) for long long
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    // add delta at 0‑based index idx
    void add(int idx, ll delta) {
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }
    // prefix sum of [0, idx)
    ll sum(int idx) const {
        ll s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    // sum over [l, r) 0‑based
    ll range_sum(int l, int r) const { return sum(r) - sum(l); }
};

vector<ll> rectangle_sum(const vector<array<ll, 3>>& pts,
                         const vector<array<ll, 4>>& qs) {
    int N = pts.size();
    int Q = qs.size();
    vector<ll> ans(Q, 0);
    if (Q == 0) return ans;

    // y‑coordinate compression
    vector<ll> ys;
    ys.reserve(N + 2 * Q);
    for (auto& p : pts) ys.push_back(p[1]);
    for (auto& q : qs) {
        ys.push_back(q[1]);  // d
        ys.push_back(q[3]);  // u
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    auto idx_of = [&](ll y) {
        return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin());
    };

    // Event structure: kind 0 = query, 1 = point
    struct Event {
        ll x;
        int kind;   // 0 query, 1 point
        int y1, y2; // for query: [y1, y2); for point: y1 is index, y2 ignored
        ll w;       // point weight
        int qid;    // query id
        int sign;   // for query: +1 or -1
    };

    vector<Event> evs;
    evs.reserve(N + 2 * Q);

    // point events
    for (auto& p : pts) {
        evs.push_back({p[0], 1, idx_of(p[1]), 0, p[2], -1, 0});
    }

    // query events: use inclusion‑exclusion at r and l
    for (int i = 0; i < Q; ++i) {
        ll l = qs[i][0], d = qs[i][1], r = qs[i][2], u = qs[i][3];
        int y1 = idx_of(d);
        int y2 = idx_of(u);
        evs.push_back({r, 0, y1, y2, 0, i, +1});
        evs.push_back({l, 0, y1, y2, 0, i, -1});
    }

    // sort events: by x, then kind (query before point)
    sort(evs.begin(), evs.end(), [](const Event& a, const Event& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.kind < b.kind;
    });

    Fenwick bit((int)ys.size());

    for (auto& e : evs) {
        if (e.kind == 1) {               // point
            bit.add(e.y1, e.w);
        } else {                          // query part
            ll s = bit.range_sum(e.y1, e.y2);
            ans[e.qid] += e.sign * s;
        }
    }

    return ans;
}
