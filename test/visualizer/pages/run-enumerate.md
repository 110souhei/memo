title: 連 (run) の列挙
lead: 同じ文字列が 2 回以上続く場所を全部見つける。真ん中で分け、真ん中をまたぐものだけを、共通部分の長さ (Z アルゴリズム) で調べる。
source: String/run-enumerate.hpp
complexity: O(N log N)

## 定義
文字列 S の区間 [l, r) が周期 p を持つとは、その中で p 文字離れた文字がいつも等しいことをいう。長さが 2p 以上で、左右どちらにも伸ばせず、p が最小の周期であるものを連 (run) という。たとえば mississippi の連は ississi (p = 3)、2 つの ss、pp (p = 1) の 4 つ。連の個数は N 未満で、文字列の中のくり返しは全部、連の中にある。

分割統治で求める (Main–Lorentz の方法)。区間 [l, r) を真ん中 m で分け、左半分だけ、右半分だけに入るくり返しは再帰で見つける。m をまたぐ周期 p のくり返しは、次のように見つかる。m と m − p (または m + p) から左右に、文字が等しい間伸ばす。左に x 文字、右に y 文字伸びたとき、x + y ≥ p なら、長さ 2p 以上のくり返しになる。

伸びる長さ x, y は「文字列の途中と、ある決まった場所との共通部分の長さ」なので、Z アルゴリズムで全部の p についてまとめて O(r − l) で求まる。最後に、全体の中でもう伸ばせないものだけを残し、同じ区間では最小の p だけを残す。

## 疑似コード
split|区間 [l, r) を真ん中 m で分ける
left|  p = 1, ..., m − l: m − p と m を比べ、左に x 文字、右に y 文字伸ばす
right|  p = 1, ..., r − m: m と m + p を比べ、同じように伸ばす
add|  x + y ≥ p なら、周期 p のくり返し。全体で左右に伸ばせなければ、連として加える
rec|  左半分と右半分を再帰で調べる
uniq|同じ区間では、最小の p だけを残す

## 用語
周期 p: p 文字離れた文字がいつも等しいこと。
Z アルゴリズム: 文字列の各位置から、先頭と何文字一致するかを O(N) で求める方法。

## 凡例
cell range: いま調べている区間
cell cur: 真ん中 m の文字
cell active: 見つかったくり返し
cell done: 連になった周期

## 問題
- [Library Checker - Run Enumerate](https://judge.yosupo.jp/problem/runenumerate) そのまま解ける
- [ARC060 F - Best Representation](https://atcoder.jp/contests/arc060/tasks/arc060_d) 接頭辞と接尾辞がくり返しになっているかを調べる

## 実装
Input text: one word of 1..16 lowercase letters. Write the parser yourself with Viz.fail('英小文字を 1〜16 文字書いてください'). parse returns the string. inputHelp: 英小文字の文字列を 1 つ (16 文字まで)。
Presets: 基本の例 (mississippi); くり返しの中のくり返し (aabaabaab); 全部同じ (aaaaaa); くり返しがない (abcab).
Random: Viz.randomWord(12, 'ab').
Work list: a stack with [0, n); pop [l, r); if r - l < 2 skip it; m = floor((l + r) / 2); push [m, r), then [l, m) (so that the left half is handled first).
For a node [l, r) all comparisons stay inside [l, r). Left case, p = 1..m-l: x = the number of i = 1, 2, ... with m - p - i >= l and S[m - p - i] = S[m - i] (consecutive from i = 1); y = the number of i = 0, 1, ... with m + i < r and S[m - p + i] = S[m + i] (consecutive from i = 0); if y > 0 and x + y >= p: the repetition is [m - p - x, m + y). Right case, p = 1..r-m: x = the number of i = 1, 2, ... with m - i >= l and S[m - i] = S[m + p - i]; y = the number of i = 0, 1, ... with m + p + i < r and S[m + i] = S[m + p + i]; if 0 < x < p and x + y >= p: the repetition is [m - x, m + p + y).
A repetition (p, L, R) is a candidate if it cannot be extended in the whole string: not (L > 0 and S[L - 1] = S[L - 1 + p]) and not (R < n and S[R] = S[R - p]). At the end: for the same [L, R) only the smallest p is kept. (Compute x and y by direct comparison.)
Views: table '文字列' (head 0..n-1, row S = the letters; in a split step the cells l..r-1 'range' and the cell m 'cur' (added); in an add step the cells L..R-1 'active' (instead of 'range'); in the last step no state); table '真ん中からの伸び' (head = `p=${p}` for p = 1..floor of the larger half, rows '左: x', '左: y', '右: x', '右: y'; filled in the split step of a node for all p of this node, null where p is too large, for the first and the last step one column with null; the column p of the found repetition 'done' in the add step (the two cells of its case)); list '見つかったくり返し' (vertical; all candidates so far as `p=${p} [${L}, ${R}) ${text}`; the new one 'active'; in the last step only the kept runs, sorted by p, then L).
The table '真ん中からの伸び' must always have the same number of columns: p = 1..max(1, ceil(n / 2)).
Steps: first at [] `長さ ${n} の文字列の、くり返しを全部探す。`; per node at [split, left, right] `[${l}, ${r}) を ${m} で分け、${m} をまたぐくり返しを調べる。`; per candidate of this node (left case in ascending p, then right case) at [add] `周期 ${p}: ${text} ([${L}, ${R})) は、もう左右に伸ばせない。`; last at [uniq] `同じ区間では最小の周期だけを残す。連は ${count} 個。`
Result: the array of [p, L, R] sorted by p, then L.

## 愚直解
input: the string S. For every 0 <= L < R <= n: the smallest p >= 1 with S[i] = S[i + p] for all L <= i < R - p; it is a run if R - L >= 2p and it cannot be extended with this p: not (L > 0 and S[L - 1] = S[L - 1 + p]) and not (R < n and S[R] = S[R - p]). Result: the array of all [p, L, R], sorted by p, then L.
