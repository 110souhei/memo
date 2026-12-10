# 偏角ソート (Argument Sort)

コード: [`Geometry/argument-sort.hpp`](../../Geometry/argument-sort.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) (ページが JavaScript 描画のため、実在は GitHub の library-checker-problems で確認)
- [ ] [ABC442 E - Laser Takahashi](https://atcoder.jp/contests/abc442/tasks/abc442_e)
- [ ] [ABC139 F - Engines](https://atcoder.jp/contests/abc139/tasks/abc139_f)
- [ ] [ABC033 D - 三角形の分類](https://atcoder.jp/contests/abc033/tasks/abc033_d)
- [ ] [ABC225 E - 7](https://atcoder.jp/contests/abc225/tasks/abc225_e)
- [ ] [典型90 009 - Three Point Angle (★6)](https://atcoder.jp/contests/typical90/tasks/typical90_i)

## 説明

整数座標の点 (x, y) を、原点から見た偏角の順に並べる。atan2 (浮動小数点) は使わず、上下の半平面に分けてから外積で比べるので誤差が出ない。

原点の周りを一周する走査 (しゃくとり法・累積和)、同じ向きの点のグループ分け、ベクトルを偏角順に並べてから連続する区間を全探索する問題などで使う。

### 並ぶ順番

- `atan2(y, x)` の昇順と同じで、偏角の範囲は (-π, π]。
- 負の x 軸方向 (偏角 -π、含まない) から反時計回りに、第3象限 → 負の y 軸 → 第4象限 → 正の x 軸 → 第1象限 → 正の y 軸 → 第2象限 → 負の x 軸 の順。
- 負の x 軸上の点 (x < 0, y = 0) は偏角 π で最後に来る。
- (1, 0) と (-1, 0) のような正反対の向きは、外積が 0 でも別の偏角として区別する。

### 原点と同じ偏角

- 原点 (0, 0) は偏角 0 (`atan2(0, 0) = 0` と同じ) とし、正の x 軸上の点 (x > 0, y = 0) と同じ偏角として扱う。
- 原点から見て同じ向きの点 ((1, 2) と (3, 6) など) は同じ偏角で、`arg_less` はどちらの順でも false を返す。同じ偏角かどうかは `!arg_less(a, b) && !arg_less(b, a)` で判定できる。

## 使い方

- `arg_less(a, b)`: a の偏角 < b の偏角 なら true。`sort` などに渡す比較関数 (strict weak ordering)。`pair<int, int>` (`P`) の点もそのまま渡せる (`pair<ll, ll>` に変換される)。O(1)
- `argument_sort(ps)`: `vector<pair<ll, ll>> ps` を偏角の昇順に並べ替える。同じ偏角の点は入力の順番を保つ (`stable_sort`)。O(N log N)

例:

- 添字を並べるとき: `sort(idx.begin(), idx.end(), [&](int i, int j) { return arg_less(ps[i], ps[j]); });`
- 時計回り (偏角の降順) にするとき: `arg_less(b, a)` で比べる。
- 正の x 軸から反時計回り (範囲 [0, 2π)) にするとき: `arg_less` の中の `half` を `(y < 0 || (y == 0 && x < 0)) ? 1 : 0` に書き換える (原点は偏角 0 で先頭になる)。issue #25 の参考記事はこちらの決め方。

## 注意

- 座標の範囲は |x|, |y| <= 2^31 - 1 (約 2.1 * 10^9)。このとき外積 |ax*by - ay*bx| <= 2(2^31 - 1)^2 < 2^63 で long long に収まる。10^9 までなら安全。これを超えるときは外積を `__int128` で計算する。

## テスト

[`test/argument-sort/`](../../test/argument-sort/) にジェネレータ・解答・愚直解がある。
