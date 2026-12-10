__int128 cross3(const pair<long long, long long>& o, const pair<long long, long long>& a, const pair<long long, long long>& b) {
    return (__int128)(a.first - o.first) * (b.second - o.second) - (__int128)(a.second - o.second) * (b.first - o.first);
}

vector<pair<long long, long long>> convex_hull(vector<pair<long long, long long>> ps) {
    sort(ps.begin(), ps.end());
    ps.erase(unique(ps.begin(), ps.end()), ps.end());
    int n = ps.size();
    if (n <= 2) return ps;
    vector<pair<long long, long long>> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross3(h[k - 2], h[k - 1], ps[i]) <= 0) k--;
        h[k++] = ps[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cross3(h[k - 2], h[k - 1], ps[i]) <= 0) k--;
        h[k++] = ps[i];
    }
    h.resize(k - 1);
    return h;
}

__int128 polygon_area2(const vector<pair<long long, long long>>& ps) {
    __int128 s = 0;
    int n = ps.size();
    for (int i = 0; i < n; i++) {
        auto& a = ps[i];
        auto& b = ps[(i + 1) % n];
        s += (__int128)a.first * b.second - (__int128)a.second * b.first;
    }
    return s;
}
