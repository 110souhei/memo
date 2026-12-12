struct MinimumEnclosingCircle {
    double x = 0, y = 0, r = 0;   // 中心と半径
    vector<int> id;               // 円周を決める点の番号 (1〜3 個)

    MinimumEnclosingCircle(const vector<pair<long long, long long>>& p) {
        int n = p.size();
        vector<int> o(n);
        iota(o.begin(), o.end(), 0);
        shuffle(o.begin(), o.end(), mt19937(chrono::steady_clock::now().time_since_epoch().count()));
        vector<pair<long long, long long>> q(n);
        for (int i = 0; i < n; i++) q[i] = p[o[i]];
        for (int i = 0; i < n; i++) {
            if (i > 0 && side(q[i]) <= 0) continue;
            id = {i}, set_circle(q[i], q[i], q[i]);
            for (int j = 0; j < i; j++) {
                if (side(q[j]) <= 0) continue;
                id = {i, j}, set_circle(q[i], q[j], q[j]);
                for (int k = 0; k < j; k++) {
                    if (side(q[k]) <= 0) continue;
                    id = {i, j, k}, set_circle(q[i], q[j], q[k]);
                }
            }
        }
        for (int& i : id) i = o[i];
        x = ax + (long double)ux / d / 2;
        y = ay + (long double)uy / d / 2;
        r = hypot((long double)ux / d, (long double)uy / d) / 2;
    }

    // 点 c が円の外なら 1、円周上なら 0、内なら -1 (誤差なし)
    int side(const pair<long long, long long>& c) const {
        long long dx = c.first - ax, dy = c.second - ay;
        __int128 v = (__int128)d * (dx * dx + dy * dy) - ux * dx - uy * dy;
        return v > 0 ? 1 : v < 0 ? -1 : 0;
    }

private:
    // 中心は (ax + ux / 2d, ay + uy / 2d)。円は (ax, ay) を通る
    long long ax = 0, ay = 0, d = 1;
    __int128 ux = 0, uy = 0;

    // b = c なら ab を直径とする円、そうでなければ 3 点 a, b, c を通る円
    void set_circle(const pair<long long, long long>& a, const pair<long long, long long>& b, const pair<long long, long long>& c) {
        ax = a.first, ay = a.second;
        long long bx = b.first - ax, by = b.second - ay;
        if (b == c) {
            ux = bx, uy = by, d = 1;
            return;
        }
        long long cx = c.first - ax, cy = c.second - ay;
        long long b2 = bx * bx + by * by, c2 = cx * cx + cy * cy;
        d = bx * cy - by * cx;
        ux = (__int128)b2 * cy - (__int128)c2 * by;
        uy = (__int128)c2 * bx - (__int128)b2 * cx;
        if (d < 0) d = -d, ux = -ux, uy = -uy;
    }
};
