bool arg_less(const pair<ll, ll>& a, const pair<ll, ll>& b) {
    auto [ax, ay] = a;
    auto [bx, by] = b;
    // 原点は (1, 0) と同じ偏角 0 として扱う
    if (ax == 0 && ay == 0) ax = 1;
    if (bx == 0 && by == 0) bx = 1;
    // 下半分 (-π, 0] なら 0、上半分 (0, π] なら 1。どちらも幅 π の半開区間なので、
    // 同じ半分の中では外積の符号で前後が決まる
    auto half = [](ll x, ll y) { return (y > 0 || (y == 0 && x < 0)) ? 1 : 0; };
    int ha = half(ax, ay), hb = half(bx, by);
    if (ha != hb) return ha < hb;
    return ax * by - ay * bx > 0;  // b が a より反時計回り側にある
}

void argument_sort(vector<pair<ll, ll>>& ps) {
    stable_sort(ps.begin(), ps.end(), arg_less);
}
