title: 2 次元スパーステーブル (長方形の最小値)
lead: 縦 2^i × 横 2^j の区画の最小値を全部の段について求めておくと、長方形の最小値は、重なりを許した 4 つの区画の最小値になる。
source: DataStructure/sparse-table-2d.hpp
complexity: 構築 O(HW log H log W)、質問 O(1)

## 定義
変化しない H × W の表について、長方形 [r1, r2) × [c1, c2) の最小値を O(1) で答える。1 次元のスパーステーブルを縦と横の両方に使う。

段 (i, j) の値 t[i][j][r][c] を、左上が (r, c) で縦 2^i × 横 2^j の区画の最小値とする。横に並んだ 2 つ (段 (i, j − 1) の (r, c) と (r, c + 2^(j−1))) か、縦に並んだ 2 つを合わせれば求まる。質問では、2^i ≤ 高さ、2^j ≤ 幅 となる最大の i, j をとり、長方形の 4 隅に合わせた 4 つの区画の最小値を答える。区画が重なっても、最小値は変わらない。

## 疑似コード
build|段 (i, j) ごとに: 縦 2^i × 横 2^j の区画の最小値を、半分の大きさの区画 2 つから求める
query|query(r1, r2, c1, c2): 2^i ≤ r2 − r1、2^j ≤ c2 − c1 となる最大の i, j をとる
corner|  長方形の 4 隅に合わせた 4 つの区画の最小値を答える

## 凡例
cell range: 質問の長方形
cell cur: 4 つの区画の左上
cell active: 答えの位置 / 使う段の値

## 問題
- [ABC228 F - Stamp Game](https://atcoder.jp/contests/abc228/tasks/abc228_f) 長方形の和の最大値を、2 次元の区間最大で求める

## 実装
Input text: first line "H W" (1 <= H <= 5, 1 <= W <= 8), then H lines of W integers 0..9, then 1..4 queries "min r1 r2 c1 c2" (0 <= r1 < r2 <= H, 0 <= c1 < c2 <= W). Write the parser yourself with Viz.fail: 1 行目に「H W」を書いてください (H は 1〜5、W は 1〜8) / 表は ${H} 行、1 行に ${W} 個書いてください (0〜9) / 質問は「min r1 r2 c1 c2」の形にしてください / 0 ≦ r1 < r2 ≦ ${H}、0 ≦ c1 < c2 ≦ ${W} にしてください / 質問は 1〜4 個にしてください. parse returns { a: [[...], ...], queries: [[r1, r2, c1, c2], ...] }. inputHelp: 1 行目に「H W」、続けて表を H 行、そのあと「min r1 r2 c1 c2」(行 r1〜r2-1、列 c1〜c2-1 の最小値) を 1 行ずつ。
Presets: 基本の例 (4 6 / 5 3 8 6 2 7 / 4 9 1 5 6 3 / 7 2 6 8 4 9 / 3 5 4 2 7 1 / min 0 3 1 5 / min 1 4 0 3 / min 0 4 0 6); 1 行だけ (1 8 / 6 2 7 4 9 1 8 3 / min 0 1 2 7 / min 0 1 0 3); 1 マス (2 2 / 4 7 / 1 9 / min 1 2 1 2 / min 0 2 0 2).
Random: H = 4, W = 6, values 0..9, 3 queries with random r1 < r2 and c1 < c2.
Levels (i, j) with 2^i <= H and 2^j <= W, built in the order (0, 1), (0, 2), ..., (1, 0), (1, 1), ... (level (0, 0) is the table itself): for j > 0 from level (i, j - 1) side by side, for j = 0 from level (i - 1, 0) one above the other.
Views: table '表 A' (head 0..W-1, rows named `${r}`; in a query step: the cells of the rectangle 'range', the top-left cells of the 4 blocks 'range cur', the cell holding the answer 'active'); table '段の値 (区画の最小値)' (the level of the step: level (0, 0) in the first step, the built level in a build step, the level used in a query step; rows r = 0..H - 2^i named `${r}`, head c = 0..W - 2^j; in a query step the cells of the 4 blocks 'active'); list '答え'.
Steps: first at [build] `段 (0, 0) は表そのもの (1 × 1 の区画)。`; per level at [build] `段 (${i}, ${j}): 縦 ${2^i} × 横 ${2^j} の区画の最小値を、${'横に並んだ' or '縦に並んだ'} 2 つの区画から求める。`; per query at [query, corner] `min ${r1} ${r2} ${c1} ${c2}: 段 (${i}, ${j}) の、縦 ${2^i} × 横 ${2^j} の区画 4 つの最小値 ${the 4 values joined with ', '} から、答えは ${m}。`; last at [] `全部の質問に答えた。`
Result: the answers.

## 愚直解
input: { a, queries }. For each [r1, r2, c1, c2] loop over the rectangle and take the minimum. Result: the answers.
