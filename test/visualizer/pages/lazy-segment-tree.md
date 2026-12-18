title: 遅延セグメント木
lead: 区間への一括の加算を、必要になるまで子に伝えないことで、区間の変更も区間の取得も O(log N) にする。
source: lazy-segtree.cpp
category: DataStructure
complexity: 構築 O(N), 区間の変更・取得 O(log N)

## 定義
数列に対して、「区間 [l, r) の全部に x を足す」と「区間 [l, r) の最小値を求める」をくり返し行うデータ構造。

普通のセグメント木で区間を変更すると、区間の中の葉を全部書き換えることになり、O(N) かかる。そこで、変更する区間にすっぽり入る頂点では、その頂点の値だけを変え、「下の全部に x を足す」というメモ (遅延) を残して終わる。あとでその下を見る必要ができたときに、メモを 1 段下の子へ伝える。

加算と最小値の組でなくても、変更どうしをまとめられ、変更を区間の値に直接反映できれば使える。

## 疑似コード
|変更(頂点 k, [l, r), x):
out|    k の区間が [l, r) の外なら: 何もしない
cover|    k の区間が [l, r) に入るなら: t[k] ← t[k] + x, lazy[k] ← lazy[k] + x
push|    それ以外: lazy[k] を 2 つの子に伝え、0 に戻す
down|        2 つの子に同じことをする
pull|        t[k] ← min(左の子の t, 右の子の t)
|
|最小値(頂点 k, [l, r)):
qcover|    k の区間が [l, r) に入るなら: t[k] を返す
qdown|    一部だけ重なるなら: lazy[k] を伝え、2 つの子の答えの小さい方を返す
ret|根の答えが [l, r) の最小値

## 用語
遅延 (lazy): まだ子に伝えていない変更のメモ。その頂点自身の値には、もう反映してある。

## 凡例
node cur: いま見ている頂点
node active: まとめて変更した頂点
node done: 答えに使った頂点
cell range: 操作の区間

## 問題
- [ALPC K - Range Affine Range Sum](https://atcoder.jp/contests/practice2/tasks/practice2_k) 1 次式の変更と区間の和
- [ALPC L - Lazy Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_l) 0 と 1 の反転と、区間の転倒数
- [Library Checker - Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) 1 次式の変更と区間の和
- [AOJ DSL_2_H - RMQ and RAQ](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_H) このページと同じ操作

## 実装
Input: parseQueries forms ['add l r x', 'min l r'], array { min 1, max 8, lo 0, hi 50 }, maxQ 6. Check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`), -50 <= x <= 50 else Viz.fail('x は -50〜50 にしてください'). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜50)。2 行目から「add l r x」(A[l] から A[r-1] に x を足す) か「min l r」(A[l] から A[r-1] の最小値) を 1 行ずつ。
Presets: 基本の例 (5 3 8 6 2 7 4 9 / add 0 6 3 / min 3 8 / add 2 4 -5 / min 0 3); 全体に足す (4 1 7 3 / add 0 4 10 / min 1 3 / add 1 2 -8 / min 0 4); 細かい区間 (6 2 9 4 1 8 5 3 / add 1 7 2 / min 1 2 / min 6 8).
Random: 8 values 0..20, 3 queries.
size = smallest power of two >= N; unused leaves are Infinity (shown '∞'). t[1..2*size-1], lazy[] (all 0).
Views: tree 't (下の数字は lazy)' (nodes k = 1..2*size-1 in order, node index k - 1, parent floor(k / 2) - 1, root -1; label = t[k] or '∞', sub = `+${lazy}` or `${lazy}` for a negative value, null if 0; per operation 'active' for the covered vertices of an add, 'done' for the covered vertices of a min, plus 'cur' for the vertex looked at); table '数列 A (いまの本当の値)' (head = 0..N-1, row A with the true current values; cells l..r-1 of the current operation 'range'); list '答え' (state done).
Recursion from the root, left child first; vertices completely outside are not a step of their own (use the key 'out' in the step of the parent if one of its children is outside).
Steps: first at [] `葉に数列を置き、下から順に最小値を書く。lazy は全部 0。`; add at a covered vertex at [cover] `頂点 ${k} の区間 [${a}, ${b}) は全部入るので、値と lazy に ${x} を足す。`; add at a partly covered vertex at [push, down] (plus out) `頂点 ${k} の区間 [${a}, ${b}) は一部だけ重なる。` followed by `lazy の ${z} を子に伝えてから下る。` (after the push) or `伝える lazy はないので、そのまま下る。`; after both children at [pull] `頂点 ${k}: min(${p}, ${q}) = ${t}。`; min at a covered vertex at [qcover] `頂点 ${k} の区間 [${a}, ${b}) は全部入るので、${t} を使う。`; min at a partly covered vertex at [qdown] with the same text as for add; at [ret] `区間 [${l}, ${r}) の最小値は ${m}。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of the min queries.

## 愚直解
input: { a: integers, queries: [{ kind: 'add', args: [l, r, x] } or { kind: 'min', args: [l, r] }] }. Process on a plain copy with loops over l..r-1; result: the array of the answers of the min queries.
