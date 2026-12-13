// 2 次元多角形の Ear Clipping により三角形分割を行う
vector<array<int, 3>> ear_clipping(const vector<pair<long long, long long>>& P) {
    int n = (int)P.size();
    if (n < 3) return {};               // 3 つ未満なら三角形は生成できない
    vector<array<int, 3>> res;

    // 多角形の向き（Signed Area）
    __int128 area2 = 0;
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        area2 += (__int128)P[i].first * P[j].second -
                 (__int128)P[i].second * P[j].first;
    }
    int sign = (area2 > 0) ? 1 : -1;     // +1: CCW, -1: CW

    // 交差（外積）関数
    auto cross_ = [&](const pair<long long, long long>& o,
                      const pair<long long, long long>& a,
                      const pair<long long, long long>& b) -> __int128 {
        return (__int128)(a.first - o.first) * (b.second - o.second) -
               (__int128)(a.second - o.second) * (b.first - o.first);
    };

    // 1, 2 つ前後リンク
    vector<int> prev(n), next(n);
    for (int i = 0; i < n; ++i) {
        prev[i] = (i - 1 + n) % n;
        next[i] = (i + 1) % n;
    }

    vector<char> alive(n, 1);

    // 頂点が凸であるか否か
    vector<char> convex(n);
    auto is_convex = [&](int i) -> bool {
        return cross_(P[prev[i]], P[i], P[next[i]]) * sign > 0;
    };
    for (int i = 0; i < n; ++i) convex[i] = is_convex(i);

    // 頂点が耳かどうか
    vector<char> ear(n);
    auto is_ear = [&](int i) -> bool {
        if (!convex[i]) return false;
        int a = prev[i], b = i, c = next[i];
        for (int j = 0; j < n; ++j) {
            if (!alive[j]) continue;
            if (j == a || j == b || j == c) continue;
            __int128 c1 = cross_(P[a], P[b], P[j]);
            __int128 c2 = cross_(P[b], P[c], P[j]);
            __int128 c3 = cross_(P[c], P[a], P[j]);
            if (sign > 0) {
                if (c1 >= 0 && c2 >= 0 && c3 >= 0) return false;
            } else {
                if (c1 <= 0 && c2 <= 0 && c3 <= 0) return false;
            }
        }
        return true;
    };
    for (int i = 0; i < n; ++i) ear[i] = is_ear(i);

    // すべての耳をスタックへ積む（FIFO/ LIFO 等は関係ない）
    vector<int> stack;
    stack.reserve(n);
    for (int i = 0; i < n; ++i) if (ear[i]) stack.push_back(i);

    int remaining = n;
    while (remaining > 2) {
        if (stack.empty()) break;           // 理論上は起きない
        int v = stack.back(); stack.pop_back();
        if (!alive[v] || !ear[v]) continue; // ステレージ的に非耳になっている
        int a = prev[v], b = v, c = next[v];
        res.push_back({a, b, c});

        // 頂点 v を除外
        alive[v] = 0;
        --remaining;
        next[a] = c;
        prev[c] = a;

        // 隣接頂点 a, c の convex / ear を再計算
        for (int u : {a, c}) {
            if (!alive[u]) continue;
            convex[u] = is_convex(u);
            ear[u] = is_ear(u);
            if (ear[u]) stack.push_back(u);
        }
    }
    return res;
}
