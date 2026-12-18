title: Implicit Treap (列の分割と結合)
lead: 位置をキーにした平衡二分木 (Treap) で、列を好きな位置で 2 つに分けたり、2 つをつないだりする。挿入も削除も O(log N)。
source: DataStructure/implicit-treap.hpp
complexity: 1 回の操作で O(log N) (期待値)

## 定義
列を二分木で持ち、木を左から順 (通りがけ順) に読んだものを列とする。各頂点に部分木の大きさを持たせると、「先頭から k 番目」が根から下るだけでわかる。キーを持たず位置で決まるので Implicit Treap という。

各頂点には乱数の優先度をつけ、親の優先度が子より大きくなるように保つ (ヒープ)。こうすると木の高さは期待値で O(log N) になる。基本の操作は 2 つで、split(t, k) は列を先頭 k 個と残りに分け、merge(a, b) は 2 つの列をつなぐ (優先度の大きい方の根を残す)。挿入は「分けて、間に新しい頂点をはさんでつなぐ」、削除は「その 1 個だけを切り出して、残りをつなぐ」で書ける。

## 疑似コード
split|split(t, k): 先頭 k 個と残りに分ける。左の子の大きさ < k なら右の子の側を分け、そうでなければ左の子の側を分ける
merge|merge(a, b): 根の優先度が大きい方を根にし、その子ともう一方を merge する
insert|insert(p, x): split(t, p) で分け、間に頂点 x をはさんで merge する
erase|erase(p): split で p 番目の 1 個だけを切り出し、残りを merge する

## 用語
優先度: 頂点ごとに決めた値。親は子より大きい。ここでは作った順に決まる擬似乱数。

## 凡例
node active: 分けた左側
node cur: 新しい頂点・消す頂点

## 問題
- [Library Checker - Dynamic Sequence Range Affine Range Sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) 区間への作用と区間の和も持たせる
- [ABC237 D - LR insertion](https://atcoder.jp/contests/abc237/tasks/abc237_d) 挿入だけ

## 実装
Input: Viz.parseQueries(text, { forms: ['insert p x', 'erase p'], array: { min: 1, max: 6, lo: 0, hi: 99 }, maxQ: 6 }); with the current length len: insert needs 0 <= p <= len (else Viz.fail(`insert の位置は 0 以上 ${len} 以下にしてください`)) and len < 10 (else Viz.fail('列は 10 個までにしてください')), 0 <= x <= 99; erase needs 0 <= p < len (else Viz.fail(`erase の位置は 0 以上 ${len - 1} 以下にしてください`)). parse returns { a, queries }. inputHelp: 1 行目に最初の列 (6 個まで、0〜99)。2 行目から「insert p x」(位置 p に x を入れる) か「erase p」(位置 p の値を消す) を 1 行ずつ (0-indexed)。
Presets: 基本の例 (10 20 30 40 / insert 2 25 / erase 0 / insert 4 50 / erase 2); 先頭と末尾 (5 6 7 / insert 0 1 / insert 4 9 / erase 4 / erase 0); 全部消す (1 2 / erase 1 / erase 0 / insert 0 3).
Random: 4 values 0..99, 4 queries, insert or erase at random (erase only when not empty).
Nodes: { val, pri, size, left, right }; the k-th created node (k = 0, 1, ..., the initial values first) gets pri = (37 * k + 23) % 100. The initial tree: merge the nodes of the initial values one by one at the end. split and merge are the usual recursive ones (split(t, k): if size(left) < k then split the right child with k - size(left) - 1, else split the left child with k).
Views: tree 'Treap (下の数字は優先度)' (a forest: all live nodes, parent = its parent or -1 for the roots; label = val, sub = pri; in split steps the nodes of the left part 'active', the single new or removed node 'cur'); list '列' (the values in order of the whole sequence after the operation, or of the parts joined with ' | ' as separate items '|' between them during split steps).
Steps: first at [] `最初の列 ${values joined with ' '} を、1 個ずつ後ろにつないで作る。`; per insert at [insert, split] `insert ${p} ${x}: 先頭 ${p} 個と残りに分ける。` then at [insert, merge] `${x} (優先度 ${pri}) を左側の後ろにつなぎ、さらに右側をつなぐ。列は ${values joined with ' '}。`; per erase at [erase, split] `erase ${p}: 先頭 ${p} 個、${p} 番目の ${v}、残りの 3 つに分ける。` then at [erase, merge] `${v} を捨てて、残りの 2 つをつなぐ。列は ${values joined with ' ' or '空'}。`
Result: the final sequence as an array.

## 愚直解
input: { a, queries }. Array splice for insert and erase. Result: the final array.
