title: 個数制限つきナップサック (スライド最大値)
lead: 重さ w の品物は、容量を w で割った余りごとに独立に考えられる。余りが同じ容量の列で、幅 k + 1 の窓の最大値をデックで求める。
source: Misc/bounded-knapsack.hpp
category: DP
complexity: O(NW)

## 定義
品物 i は重さ w_i、価値 v_i で、k_i 個まで使える。重さの合計が W 以下で、価値の合計を最大にする。品物を 1 個ずつに分けると O(W Σk) かかる。

dp[c] を「重さの合計 c 以下での価値の最大値」とする。品物 (w, v, k) を足すとき、新しい dp'[r + t w] = max over t − k ≤ s ≤ t of dp[r + s w] + (t − s) v。容量を w で割った余り r ごとに、列 r, r + w, r + 2w, ... だけを見ればよい。dp[r + s w] − s v の幅 k + 1 の窓での最大値を、値が減っていくように保つデック (スライド最大値) で求めると、1 品物あたり O(W)。

## 疑似コード
item|品物 (w, v, k) ごとに
residue|  余り r = 0..w−1 ごとに、容量 r, r + w, r + 2w, ... の列を見る
push|    t 番目: dp[r + t w] − t v をデックの後ろに入れる (それ以下の値は後ろから捨てる)
pop|    窓 (s ≥ t − k) から出たものを前から捨てる
best|    dp'[r + t w] = (デックの先頭の値) + t v
end|dp[W] が答え

## 用語
スライド最大値: 幅の決まった窓をずらしながら、窓の中の最大値を求める方法。デックに「後から来た大きい値に負けない」候補だけを残す。

## 凡例
cell range: いまの余りの列
cell active: デックに入っている候補
cell cur: いま求めた容量

## 問題
- [AOJ DPL_1_G - Knapsack Problem with Limitations](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_G) このページと同じ問題

## 実装
Input text: first line "N W" (1 <= N <= 3, 1 <= W <= 12), then N lines "w v k" (1 <= w <= W, 1 <= v <= 20, 1 <= k <= 5). Write the parser yourself with Viz.fail: 1 行目に「品物の数 容量」を書いてください (品物は 1〜3 個、容量は 1〜12) / 品物は「重さ 価値 個数」の形で ${N} 行書いてください / 重さは 1〜${W}、価値は 1〜20、個数は 1〜5 にしてください. parse returns { W, items: [{ w, v, k }] }. inputHelp: 1 行目に「品物の数 容量」、続けて品物「重さ 価値 個数」を 1 行ずつ (3 個まで)。
Presets: 基本の例 (3 10 / 3 5 2 / 2 3 3 / 4 7 1); 1 種類 (1 12 / 5 9 2); 軽いものがたくさん (2 9 / 1 2 5 / 3 7 2).
Random: N = 2, W = 10, items with w 1..5, v 1..12, k 1..4.
dp starts with 0 for every c (weight at most c). For each item: nw = a new array; for each r = 0..w-1, an empty deque; for t = 0, 1, ... while r + t w <= W: val = dp[r + t w] - t v; remove from the back the entries with value <= val; push (t, val) to the back; remove from the front the entries with s < t - k; nw[r + t w] = front value + t v. Then dp = nw.
Views: table 'dp' (head 0..W; rows 'dp (前)' = dp before the current item and 'dp (後)' = nw (null for cells not computed yet for this item); in a residue step the cells of the residue class in both rows 'range'; in a best step the cells of the deque entries in row 'dp (前)' 'active' and the cell just computed in row 'dp (後)' 'cur'); list 'デック (容量)' (the capacities r + s w of the deque entries, front first); list '品物' (one item per item `重さ ${w}, 価値 ${v}, ${k} 個`, the current one state 'active').
Steps: per item at [item] `品物 ${i}: 重さ ${w}、価値 ${v}、${k} 個まで。`; per residue at [residue] `余り ${r}: 容量 ${capacities joined with ', '} の列を見る。`; per capacity c = r + t w at [push, pop, best] `容量 ${c}: 窓 s = ${max(0, t - k)}〜${t} で dp[${r} + s·${w}] − s·${v} が最大なのは s = ${s}。dp = ${nw[c]}。`; last at [end] `容量 ${W} での価値の最大値は ${dp[W]}。`
Result: dp[W].

## 愚直解
input: { W, items }. Enumerate every count vector (0..k_i for each item); among those with total weight <= W take the largest total value (0 when nothing fits). Result: that value.
