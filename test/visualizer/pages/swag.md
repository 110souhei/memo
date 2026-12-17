title: SWAG (キューの最小値)
lead: 2 本のスタックでキューを作り、先頭からの取り出しと末尾への追加をしながら、全体の最小値をいつでも O(1) で答える。
source: DataStructure/swag.hpp
complexity: 1 回あたりならし O(1)

## 定義
Sliding Window Aggregation (SWAG) は、キュー (先に入れたものが先に出る入れ物) の中身全部をまとめた値 (最小値・積・関数の合成など) を、いつでも答えられるデータ構造。逆元が要らないので、引き算で戻せない演算でも使える。

キューを前側と後ろ側の 2 本のスタックで表す。前側の各要素には「その要素から前側の最後まで」の最小値をつけておき、後ろ側は全体の最小値だけを持つ。前側が空のときに取り出すなら、後ろ側の要素を全部前側へ移す。どの要素も移るのは 1 回だけなので、ならすと 1 回の操作は O(1) になる。

## 疑似コード
|追加(x):
push|    後ろ側に x を積む, backMin ← min(backMin, x)
|
|取り出し:
move|    前側が空なら: 後ろ側を上から順に前側へ移し、それまでの最小値をつける
reset|        backMin ← ∞
pop|    前側の上を取り除く
|
|最小値:
min|    min(前側の上の最小値, backMin) を返す

## 用語
ならし計算量: 1 回ごとではなく、全部の操作の合計を回数で割った計算量。
しゃくとり法との関係: 区間の右端を進めるのが追加、左端を進めるのが取り出しになる。

## 凡例
cell active: 前側の要素
cell range: 後ろ側の要素
cell cur: いま動かした要素
cell done: 答え

## 問題
- [Library Checker - Queue Operate All Composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) 関数の合成を載せる
- [AOJ DSL_3_D - Sliding Minimum Element](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_3_D) 長さが決まった窓の最小値

## 実装
Input: parseQueries forms ['push x', 'pop', 'min'] without array, maxQ 24. Check 0 <= x <= 99 else Viz.fail('x は 0〜99 にしてください'); simulate the size: pop or min on an empty queue: Viz.fail('キューが空のときは pop と min を使えません'). parse returns { queries }. inputHelp: 操作を 1 行ずつ: 「push x」は末尾に x (0〜99) を追加、「pop」は先頭を取り出す、「min」は全体の最小値。
Presets: 基本の例 (push 5 / push 3 / push 8 / min / pop / min / pop / min / push 4 / push 9 / min / pop / min); 長さ 3 の窓 (push 4 / push 2 / push 6 / min / push 1 / pop / min / push 7 / pop / min / push 5 / pop / min / push 8 / pop / min); 増えていく列 (push 1 / push 2 / push 3 / push 4 / min / pop / min / pop / min / pop / min).
Random: 14 operations, the size stays between 0 and 5, pop and min only when the queue is not empty.
Front stack: array of { v, m } (the last one is the top = the head of the queue).
Views: main table 'キュー (左が先頭)' with head = positions 0..max-1 where max = the largest size that the queue reaches in the whole input, rows '値' (front elements from the top down, state 'active', then back elements in order of insertion, state 'range'; unused cells null), '前側の最小値' (m of the front elements, null for the others); plus 'cur' on the value that was just pushed or moved; list '前側 (右が上)' (values, active); list '後ろ側 (右が上)' (values, range); list 'backMin' (one item, number or '∞'); list '答え' (state done).
Steps: first at [] `キューは空。`; push at [push] `後ろ側に x を積む。backMin = m。`; pop: if the front is empty first one step per moved element at [move] `前側が空なので、後ろ側の上の x を前側へ移す。つける最小値は m。` (backMin becomes '∞' at the last moved element, then also the key 'reset'), then at [pop] `先頭の x を取り除く。`; min at [min] `前側の最小値は a、後ろ側の最小値は b。全体の最小値は c。` ('∞' for an empty side); last at [] `全部の操作が終わった。`
Result: the array of the answers of the min operations.

## 愚直解
input: { queries: [{ kind: 'push', args: [x] } or { kind: 'pop', args: [] } or { kind: 'min', args: [] }] }. Use a plain array as the queue and Math.min over all elements; result: the array of the answers of the min operations.
