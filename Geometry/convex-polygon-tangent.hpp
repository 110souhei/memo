// 凸多角形 (反時計回り、狭義凸、整数座標) の外側の点 q から引いた 2 本の接線の接点を O(log N) で求める。
// 戻り値 (i, j): すべての頂点 k について cross(P[i] - q, P[k] - q) >= 0 (q から見て最も時計回り側)、
//                cross(P[j] - q, P[k] - q) <= 0 (最も反時計回り側)。q が辺の延長上にあって 2 頂点が条件を満たすときは q に近い方。
// q から見た頂点の偏角は周に沿って単峰なので、KACTL の extrVertex (凸多角形の極値頂点の二分探索) の比較を偏角の比較に置き換えて使う。
// 外積は __int128。
pair<int, int> polygon_tangents(const vector<pair<long long, long long>>& P, pair<long long, long long> q) {
    int n = P.size();
    auto cr = [&](int a, int b) {   // sign of cross(P[a] - q, P[b] - q)
        a %= n, b %= n;
        __int128 v = (__int128)(P[a].first - q.first) * (P[b].second - q.second) - (__int128)(P[a].second - q.second) * (P[b].first - q.first);
        return (v > 0) - (v < 0);
    };
    auto d2 = [&](int a) {
        __int128 dx = P[a].first - q.first, dy = P[a].second - q.second;
        return dx * dx + dy * dy;
    };
    // dir = +1: 偏角が最大 (最も反時計回り) の頂点, dir = -1: 最小の頂点
    auto extreme = [&](int dir) {
        auto cmp = [&](int a, int b) { return dir * cr(a, b); };   // > 0 なら b の方が極値側
        auto extr = [&](int i) { return cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0; };
        int lo = 0, hi = n, res = -1;
        if (extr(0)) res = 0;
        while (res == -1 && lo + 1 < hi) {
            int m = (lo + hi) / 2;
            if (extr(m)) { res = m; break; }
            int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
            (ls < ms || (ls == ms && ls == cmp(lo, m)) ? hi : lo) = m;
        }
        if (res == -1) res = lo;
        // 偏角が同じ隣の頂点 (q が辺の延長上) があれば q に近い方
        for (int nb : {(res + 1) % n, (res + n - 1) % n})
            if (cr(res, nb) == 0 && d2(nb) < d2(res)) res = nb;
        return res;
    };
    return {extreme(-1), extreme(+1)};
}
