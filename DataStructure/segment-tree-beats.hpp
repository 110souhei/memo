struct SegmentTreeBeats {
    // mx2, mn2 は 2 番目に大きい / 小さい値 (狭義)。なければ -INF, INF
    struct Node {
        ll sum, mx1, mx2, mn1, mn2, lz;
        int mxc, mnc, len;
    };
    int n;
    vector<Node> d;

    SegmentTreeBeats(int n = 0) : SegmentTreeBeats(vector<ll>(n, 0)) {}
    SegmentTreeBeats(const vector<ll>& a) : n(a.size()) {
        int m = 2;
        while (m < 2 * n) m <<= 1;
        d.assign(m, Node{0, -INF, -INF, INF, INF, 0, 0, 0, 0});
        if (n > 0) build(1, 0, n, a);
    }

    void chmin(int l, int r, ll x) {
        if (l < r) chmin(1, 0, n, l, r, x);
    }
    void chmax(int l, int r, ll x) {
        if (l < r) chmax(1, 0, n, l, r, x);
    }
    void add(int l, int r, ll x) {
        if (l < r) add(1, 0, n, l, r, x);
    }
    ll get_sum(int l, int r) { return l < r ? get_sum(1, 0, n, l, r) : 0; }
    ll get_max(int l, int r) { return l < r ? get_max(1, 0, n, l, r) : -INF; }
    ll get_min(int l, int r) { return l < r ? get_min(1, 0, n, l, r) : INF; }
    ll get(int k) { return get_sum(k, k + 1); }

private:
    void build(int k, int l, int r, const vector<ll>& a) {
        d[k].len = r - l;
        if (r - l == 1) {
            d[k].sum = d[k].mx1 = d[k].mn1 = a[l];
            d[k].mxc = d[k].mnc = 1;
            return;
        }
        int m = (l + r) / 2;
        build(2 * k, l, m, a);
        build(2 * k + 1, m, r, a);
        update(k);
    }

    void update(int k) {
        Node &t = d[k], &a = d[2 * k], &b = d[2 * k + 1];
        t.sum = a.sum + b.sum;
        if (a.mx1 > b.mx1) {
            t.mx1 = a.mx1, t.mxc = a.mxc, t.mx2 = max(a.mx2, b.mx1);
        } else if (a.mx1 < b.mx1) {
            t.mx1 = b.mx1, t.mxc = b.mxc, t.mx2 = max(a.mx1, b.mx2);
        } else {
            t.mx1 = a.mx1, t.mxc = a.mxc + b.mxc, t.mx2 = max(a.mx2, b.mx2);
        }
        if (a.mn1 < b.mn1) {
            t.mn1 = a.mn1, t.mnc = a.mnc, t.mn2 = min(a.mn2, b.mn1);
        } else if (a.mn1 > b.mn1) {
            t.mn1 = b.mn1, t.mnc = b.mnc, t.mn2 = min(a.mn1, b.mn2);
        } else {
            t.mn1 = a.mn1, t.mnc = a.mnc + b.mnc, t.mn2 = min(a.mn2, b.mn2);
        }
    }

    // mx2 < x < mx1 のとき、最大値だけを x に下げる
    void apply_chmin(Node& t, ll x) {
        t.sum += (x - t.mx1) * t.mxc;
        if (t.mx1 == t.mn1) t.mn1 = x;
        else if (t.mx1 == t.mn2) t.mn2 = x;
        t.mx1 = x;
    }
    void apply_chmax(Node& t, ll x) {
        t.sum += (x - t.mn1) * t.mnc;
        if (t.mn1 == t.mx1) t.mx1 = x;
        else if (t.mn1 == t.mx2) t.mx2 = x;
        t.mn1 = x;
    }
    void apply_add(Node& t, ll x) {
        t.sum += x * t.len;
        t.mx1 += x, t.mn1 += x;
        if (t.mx2 != -INF) t.mx2 += x;
        if (t.mn2 != INF) t.mn2 += x;
        t.lz += x;
    }

    void push(int k) {
        Node& t = d[k];
        for (int i = 2 * k; i <= 2 * k + 1; i++) {
            Node& c = d[i];
            if (t.lz != 0) apply_add(c, t.lz);
            if (c.mx1 > t.mx1) apply_chmin(c, t.mx1);
            if (c.mn1 < t.mn1) apply_chmax(c, t.mn1);
        }
        t.lz = 0;
    }

    void chmin(int k, int l, int r, int a, int b, ll x) {
        if (b <= l || r <= a || d[k].mx1 <= x) return;
        if (a <= l && r <= b && d[k].mx2 < x) {
            apply_chmin(d[k], x);
            return;
        }
        push(k);
        int m = (l + r) / 2;
        chmin(2 * k, l, m, a, b, x);
        chmin(2 * k + 1, m, r, a, b, x);
        update(k);
    }
    void chmax(int k, int l, int r, int a, int b, ll x) {
        if (b <= l || r <= a || d[k].mn1 >= x) return;
        if (a <= l && r <= b && d[k].mn2 > x) {
            apply_chmax(d[k], x);
            return;
        }
        push(k);
        int m = (l + r) / 2;
        chmax(2 * k, l, m, a, b, x);
        chmax(2 * k + 1, m, r, a, b, x);
        update(k);
    }
    void add(int k, int l, int r, int a, int b, ll x) {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) {
            apply_add(d[k], x);
            return;
        }
        push(k);
        int m = (l + r) / 2;
        add(2 * k, l, m, a, b, x);
        add(2 * k + 1, m, r, a, b, x);
        update(k);
    }

    ll get_sum(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return d[k].sum;
        push(k);
        int m = (l + r) / 2;
        return get_sum(2 * k, l, m, a, b) + get_sum(2 * k + 1, m, r, a, b);
    }
    ll get_max(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a) return -INF;
        if (a <= l && r <= b) return d[k].mx1;
        push(k);
        int m = (l + r) / 2;
        return max(get_max(2 * k, l, m, a, b), get_max(2 * k + 1, m, r, a, b));
    }
    ll get_min(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a) return INF;
        if (a <= l && r <= b) return d[k].mn1;
        push(k);
        int m = (l + r) / 2;
        return min(get_min(2 * k, l, m, a, b), get_min(2 * k + 1, m, r, a, b));
    }
};
