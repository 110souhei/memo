title: ヒストグラムの最大長方形
lead: 棒グラフの中に収まる、いちばん大きな長方形の面積を、スタックで 1 回なぞるだけで求める。
source: Misc/largest-rectangle.hpp
complexity: O(N)

## 定義
幅 1 の棒が N 本、すき間なく並んでいる。i 番目の棒の高さを h[i] とする。連続する区間 [l, r] を選ぶと、幅が区間の長さ、高さが区間内の最小値の長方形が作れる。その面積の最大値を求める。

最大の長方形は、必ずどれかの棒を「高さを決める棒」に持つ。そこで棒ごとに、自分より低い棒に当たるまで左右に広げた長方形を調べる。どこまで広げられるかは、高さが増える順に棒を積んだスタックからわかる。

## 疑似コード
init|S ← 空のスタック, best ← 0
scan|i = 0, 1, ..., N (h[N] = 0 とみなす) の順に:
pop|    S の一番上の棒 j が h[j] ≧ h[i] である間:
pop|        j を取り出す
left|        左端 ← (S が空なら 0、そうでなければ S の一番上 + 1)
left|        best ← max(best, h[j] × (i - 左端))
push|    i を S に積む
end|best が答え

## 用語
スタック S: まだ右端が決まっていない棒。下から上へ高さが増える順に並んでいる。
右端: h[j] 以上の棒が続くのは i の手前まで。だから j が取り出されるときに決まる。
左端: j の 1 つ下に積まれている棒は h[j] より低いので、そのすぐ右まで広げられる。

## 凡例
bar cur: いま見ている棒 i
bar active: スタックの中
bar off: 取り出した棒
bar done: いまの最大の長方形

## 問題
- [AOJ DPL_3_C - Largest Rectangle in a Histogram](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_3_C) そのまま
- [ABC189 C - Mandarin Orange](https://atcoder.jp/contests/abc189/tasks/abc189_c) そのまま (N が小さいので O(N^2) でも解ける)

## 実装
Input: parseArray min 1, max 16, lo 0, hi 20. inputHelp: 棒の高さを空白で区切って書く (0〜20、16 本まで)。
Presets: 基本の例 (2 1 4 5 1 3 3 4); 増えてから減る (1 2 3 4 5 4 3 2 1); 同じ高さ (3 3 3 3 3); 谷がある (6 5 2 4 6 5 1 3).
Random: 9 values 1..10.
Views: bars 'ヒストグラム' (bar states: active in the stack, off after being taken out, plus cur for i; boxes: the best rectangle so far, if any, as state 'done' group 0 without a label, and in a pop step also the rectangle that is being tested as state 'alt' with label = its area); list 'S (右が上)' with items `${j}`; list '最大の面積' with one item best.
Steps: first at [init] `スタックは空、最大の面積は 0。`; for each popped bar one step at [pop, left], after the pop and the update: `h[j] = x ≧ h[i] = y なので、棒 j の右端が決まる。幅 w × 高さ x = A。` plus ` 最大を更新。` if best grew (for i = N write `右端に着いたので、棒 j の右端が決まる。幅 w × 高さ x = A。`); for each i < N at [scan, push] `棒 i (高さ x) を S に積む。`; last at [end] `最大の長方形の面積は B。`
Result: best.

## 愚直解
input: an array h of non-negative integers. Result: the maximum over all l <= r of (r - l + 1) * min(h[l..r]), by two nested loops.
