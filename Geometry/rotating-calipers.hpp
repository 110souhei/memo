// FILE: Geometry/rotating-calipers.hpp
// Updated to safely handle large products without overflow.

double polygon_width(const vector<pair<long long,long long>>& P) {
    int n = (int)P.size();
    if (n < 3) return 0.0;
    int j = 1;
    long double min_w = 1e100L;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        long long ex = P[ni].first - P[i].first;
        long long ey = P[ni].second - P[i].second;
        long long len2 = ex * ex + ey * ey;
        auto cross_val = [&](int v) -> long long {
            long long vx = P[v].first - P[i].first;
            long long vy = P[v].second - P[i].second;
            return ex * vy - ey * vx;
        };
        while (true) {
            int nj = (j + 1) % n;
            if (cross_val(nj) > cross_val(j))
                j = nj;
            else
                break;
        }
        long long cross = cross_val(j);
        long double width = (long double)cross / sqrtl((long double)len2);
        if (width < min_w) min_w = width;
    }
    return (double)min_w;
}

double min_area_rectangle(const vector<pair<long long,long long>>& P) {
    int n = (int)P.size();
    if (n < 3) return 0.0;

    int curK = 0, curL = 0, curM = 0;
    int i0 = 0, i1 = 1;
    long long ex = P[i1].first - P[i0].first;
    long long ey = P[i1].second - P[i0].second;

    auto cross_i0 = [&](int v) -> long long {
        long long vx = P[v].first - P[i0].first;
        long long vy = P[v].second - P[i0].second;
        return ex * vy - ey * vx;
    };
    auto dot_i0   = [&](int v) -> long long {
        long long vx = P[v].first - P[i0].first;
        long long vy = P[v].second - P[i0].second;
        return ex * vx + ey * vy;
    };

    long long bestCross = -1;
    long long bestDot   = LLONG_MAX;
    long long maxDot    = LLONG_MIN;
    for (int j = 0; j < n; ++j) {
        long long c = cross_i0(j);
        if (c > bestCross) {
            bestCross = c;
            curK = j;
        }
        long long d = dot_i0(j);
        if (d < bestDot) {
            bestDot = d;
            curL = j;
        }
        if (d > maxDot) {
            maxDot = d;
            curM = j;
        }
    }

    long long widthNum   = maxDot - bestDot;
    long long heightNum  = bestCross;
    __int128 bestAreaNum = (__int128)widthNum * heightNum;
    long long bestDenom   = ex * ex + ey * ey;

    for (int i = 0; i < n; ++i) {
        int ni   = (i + 1) % n;
        ex = P[ni].first - P[i].first;
        ey = P[ni].second - P[i].second;
        long long len2 = ex * ex + ey * ey;

        auto cross_i = [&](int v) -> long long {
            long long vx = P[v].first - P[i].first;
            long long vy = P[v].second - P[i].second;
            return ex * vy - ey * vx;
        };
        auto dot_i   = [&](int v) -> long long {
            long long vx = P[v].first - P[i].first;
            long long vy = P[v].second - P[i].second;
            return ex * vx + ey * vy;
        };

        while (true) {
            int nk = (curK + 1) % n;
            if (cross_i(nk) > cross_i(curK))
                curK = nk;
            else
                break;
        }
        while (true) {
            int nm = (curM + 1) % n;
            if (dot_i(nm) > dot_i(curM))
                curM = nm;
            else
                break;
        }
        while (true) {
            int nl = (curL + 1) % n;
            if (dot_i(nl) < dot_i(curL))
                curL = nl;
            else
                break;
        }

        widthNum  = dot_i(curM) - dot_i(curL);
        heightNum = cross_i(curK);
        if (heightNum < 0) heightNum = -heightNum;

        __int128 areaNum = (__int128)widthNum * heightNum;

        // Use long double for safe comparison of fractional areas.
        long double lhs = (long double)areaNum * bestDenom;
        long double rhs = (long double)bestAreaNum * len2;
        if (lhs < rhs) {
            bestAreaNum = areaNum;
            bestDenom   = len2;
        }
    }

    long double area = (long double)bestAreaNum / (long double)bestDenom;
    return (double)area;
}
