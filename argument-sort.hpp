/**
 * 【要確認】このライブラリで解けるか確かめて [x] を付ける (問題の選定は Claude の推測)
 * [ ] Sort Points by Argument (Library Checker): https://judge.yosupo.jp/problem/sort_points_by_argument
 * [ ] ABC442 E - Laser Takahashi: https://atcoder.jp/contests/abc442/tasks/abc442_e
 * [ ] ABC139 F - Engines: https://atcoder.jp/contests/abc139/tasks/abc139_f
 * [ ] ABC033 D - 三角形の分類: https://atcoder.jp/contests/abc033/tasks/abc033_d
 * [ ] ABC225 E - 7: https://atcoder.jp/contests/abc225/tasks/abc225_e
 * [ ] 典型90 009 - Three Point Angle (★6): https://atcoder.jp/contests/typical90/tasks/typical90_i
 *
 * @brief 偏角ソート (Argument Sort)
 * 説明: 整数座標の点 (x, y) を、原点から見た偏角の順に並べる。atan2 (浮動小数点) は使わず、
 *       上下の半平面に分けてから外積で比べるので誤差が出ない。
 *       原点の周りを一周する走査 (しゃくとり法・累積和)、同じ向きの点のグループ分け、
 *       ベクトルを偏角順に並べてから連続する区間を全探索する問題などで使う。
 * 順番: atan2(y, x) の昇順と同じで、偏角の範囲は (-π, π]。
 *       負の x 軸方向 (偏角 -π、含まない) から反時計回りに
 *       第3象限 → 負の y 軸 → 第4象限 → 正の x 軸 → 第1象限 → 正の y 軸 → 第2象限 → 負の x 軸 の順。
 *       負の x 軸上の点 (x < 0, y = 0) は偏角 π で最後に来る。
 *       (1, 0) と (-1, 0) のような正反対の向きは、外積が 0 でも別の偏角として区別する。
 * 原点: (0, 0) は偏角 0 (atan2(0, 0) = 0 と同じ) とし、正の x 軸上の点 (x > 0, y = 0) と同じ偏角として扱う。
 * 同じ偏角: 原点から見て同じ向きの点 ((1, 2) と (3, 6) など) は同じ偏角で、arg_less はどちらの順でも false を返す。
 *       同じ偏角かどうかは !arg_less(a, b) && !arg_less(b, a) で判定できる。
 * 座標の範囲: |x|, |y| <= 2^31 - 1 (約 2.1 * 10^9)。このとき外積 |ax*by - ay*bx| <= 2(2^31 - 1)^2 < 2^63 で
 *       long long に収まる。10^9 までなら安全。これを超えるときは外積を __int128 で計算する。
 * 関数:
 *   arg_less(a, b): a の偏角 < b の偏角 なら true。sort などに渡す比較関数 (strict weak ordering)。O(1)
 *                   pair<int, int> (P) の点もそのまま渡せる (pair<ll, ll> に変換される)
 *   argument_sort(ps): vector<pair<ll, ll>> ps を偏角の昇順に並べ替える。
 *                      同じ偏角の点は入力の順番を保つ (stable_sort)。O(N log N)
 * 使い方:
 *   添字を並べるとき: sort(idx.begin(), idx.end(), [&](int i, int j) { return arg_less(ps[i], ps[j]); });
 *   時計回りにするとき: arg_less(b, a) で比べる (偏角の降順)
 *   正の x 軸から反時計回り (範囲 [0, 2π)) にするときは、arg_less の half を
 *   (y < 0 || (y == 0 && x < 0)) ? 1 : 0 に書き換える (原点は偏角 0 で先頭になる)
 */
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
