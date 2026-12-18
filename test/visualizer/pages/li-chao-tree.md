title: Li Chao 木
lead: 直線の追加と、ある x での最小値の問い合わせを、区間の真ん中で勝つ直線だけを頂点に残して O(log N) で処理する。
source: DataStructure/li-chao-tree.hpp
complexity: 追加・問い合わせとも O(log N)

## 定義
直線 y = a x + b をいくつも加えながら、「ある x での y の最小値」を答えるデータ構造。x がとりうる値の範囲をセグメント木のように分け、各頂点に直線を 1 本だけ持たせる。

直線 f を加えるときは根から始め、頂点の区間の真ん中 m で、頂点の直線 g と f を比べて、小さい方を頂点に残す。2 本の直線は 1 回しか交わらないので、負けた方が勝つ可能性があるのは、左端で勝っていれば左半分、右端で勝っていれば右半分だけである。そちらの子へ進んで同じことをする。x での最小値は、根から x を含む葉までに通る頂点の直線の値の最小値になる。

## 疑似コード
add|直線 f を加える: 根から始める
mid|    頂点の区間の真ん中 m で、f の方が小さければ、頂点の直線と f を入れ替える
side|    左端で f の方が小さければ f を左の子へ、右端で小さければ右の子へ。どちらでもなければ捨てる
query|x での最小値: 根から x を含む葉まで下り、通った頂点の直線の値の最小値

## 用語
区間 [l, r): 頂点が受け持つ x の範囲 (x は整数 0〜7)。

## 凡例
node cur: いまの頂点
node active: 直線を置いた頂点
node done: 問い合わせで通った頂点
edge active: いま加える直線
point done: 問い合わせの答え

## 問題
- [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) Convex Hull Trick
- [Library Checker - Line Add Get Min](https://judge.yosupo.jp/problem/line_add_get_min) 問い合わせを先読みして座標を集める
- [Library Checker - Segment Add Get Min](https://judge.yosupo.jp/problem/segment_add_get_min) 線分を区間の頂点に分けて加える

## 実装
Input: Viz.parseQueries(text, { forms: ['add a b', 'min x'], maxQ: 8 }); check -20 <= a, b <= 20 else Viz.fail('a と b は -20〜20 にしてください'), 0 <= x <= 7 else Viz.fail('x は 0〜7 にしてください'). parse returns queries. inputHelp: 「add a b」(直線 y = ax + b を加える) か「min x」(x での最小値、x は 0〜7) を 1 行ずつ。
Presets: 基本の例 (add 1 0 / add -1 6 / min 2 / add 0 2 / min 3 / min 7); 入れ替えが起きる (add 2 -3 / add -2 10 / add 0 4 / min 0 / min 4 / min 7); 平行な直線 (add 1 3 / add 1 1 / min 5 / add 1 2 / min 0).
Random: 6 queries, the first two add, then add or min at random, a -4..4, b -10..10, x 0..7.
Tree: x in 0..7, node k (1..15, heap order) covers [l, r), m = (l + r) >> 1 (the left child covers [l, m), the right [m, r)). add at node k with interval [l, r): if empty, put f and stop; if f(m) < g(m) swap f and g (now g = the line kept); if r - l == 1 stop (f is discarded); if f(l) < g(l) go left; else if f(r - 1) < g(r - 1) go right; else discard. min x: walk from the root to the leaf of x, min of the values of the lines on the visited nodes (null if none).
Line text: `${a}x${b >= 0 ? ' + ' + b : ' - ' + (-b)}` (a = 0: just b; a = 1: 'x', a = -1: '-x').
Views: tree 'Li Chao 木 (下は区間)' (nodes k = 1..15, node index k - 1, parent floor(k / 2) - 1, root -1; label = the line text or '空', sub = `[${l}, ${r})`; 'active' for nodes holding a line, plus 'cur' for the node of this step, 'done' for the nodes on the path of the current min query); plane 'グラフ' (x 0..7: every added line as a line from (0, f(0)) to (7, f(7)) with state '' (the line being added 'active'); in a min step the point (x, answer) 'done'); list '答え' (state done; null shown as 'なし').
Steps: per add at [add] `直線 ${f} を加える。`; per visited node at [mid, side] `頂点 ${k} [${l}, ${r}): x = ${m} で ${f} は ${f(m)}、${g} は ${g(m)}。` followed by `${winner} を残し、${loser} を${'左の子へ' or '右の子へ'}進める。` or `${winner} を残し、${loser} は捨てる。`; an empty node at [mid] `頂点 ${k} は空なので、${f} を置く。`; per min at [query] `x = ${x}: 通った頂点の直線の値は ${values joined with ', '}。最小値は ${ans}。` or `x = ${x}: まだ直線がない。`
Result: the array of the answers of the min queries (null when there is no line).

## 愚直解
input: array of { kind, args }. Keep all lines; min x = the minimum of a x + b over the lines added so far, null if none. Result: the answers.
