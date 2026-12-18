title: 動的セグメント木 (使う添字の分だけ頂点を作る)
lead: 頂点 1 つに添字 1 つを持たせ、値を入れた添字の分だけ頂点を作る。区間は根で [0, N)、子で半分ずつなので、深さは log N で収まる。
source: DataStructure/dynamic-segment-tree.hpp
complexity: 更新・取得とも O(log N)、メモリ O(触った添字の数)

## 定義
長さ N が 10^18 のように大きく、先に座標圧縮もできないとき、普通のセグメント木は配列を作れない。動的セグメント木は、値を入れた添字の分だけ頂点を作る。

このライブラリでは、1 つの頂点が 1 つの添字とその値を持ち、頂点の区間は根で [0, N)、左の子で [l, m)、右の子で [m, r) (m は真ん中) とする。添字 p を入れるとき、p が左半分なら左の子へ、右半分なら右の子へ下り、空いた場所に頂点を作る。「左の子孫の添字 < 自分の添字 < 右の子孫の添字」を保つため、下りる途中で自分の添字と入れ替えることがある。各頂点は部分木の値の和を持ち、区間の和は根から下りて求める。

## 疑似コード
set|set(p, x): 根から下りる
new|  頂点がなければ、ここに添字 p の頂点を作る
same|  頂点の添字が p なら、値を x にする
left|  p < m なら左へ。頂点の添字の方が小さければ入れ替え、小さい方を持って下りる
right|  p ≥ m なら右へ。頂点の添字の方が大きければ入れ替え、大きい方を持って下りる
prod|prod(l, r): 根から下り、添字が [l, r) に入る頂点の値を足す

## 凡例
node cur: いま見ている頂点
node active: 作った / 書き換えた頂点
node range: 和に入った頂点

## 問題
- [Library Checker - Point Set Range Composite (Large Array)](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) N が 10^9 で、演算が一次関数の合成
- [ABC241 D - Sequence Query](https://atcoder.jp/contests/abc241/tasks/abc241_d) 値ごとの個数を数える木にして、k 番目を探す

## 実装
Input: Viz.parseQueries(text, { forms: ['set p x', 'prod l r'], maxQ: 10 }) (no array line); N = 16; check 0 ≦ p < 16 ('p は 0〜15 にしてください'), 0 ≦ x ≦ 9 ('x は 0〜9 にしてください'), 0 ≦ l < r ≦ 16 ('0 ≦ l < r ≦ 16 にしてください'). parse returns { queries }. inputHelp: 「set p x」(A[p] を x にする) か「prod l r」(A[l]〜A[r-1] の和) を 1 行ずつ (N = 16、はじめは全部 0、10 個まで)。
Presets: 基本の例 (set 5 3 / set 12 7 / set 2 4 / set 9 1 / prod 0 10 / set 5 6 / prod 3 13); 入れ替えが起きる (set 3 1 / set 6 2 / set 1 5 / set 7 4 / prod 0 16); 右に偏る (set 15 1 / set 14 2 / set 13 3 / set 12 4 / prod 12 16).
Random: 7 queries: set (p 0..15, x 1..9) or prod (0 ≤ l < r ≤ 16); the first one is a set.
Node: { idx, val, sum, left, right }; the interval is passed while descending. set(p, x) from the root with [0, 16): if the node is missing, create it; if node.idx == p, set val; else m = (l + r) / 2; if p < m: if node.idx < p, swap (node.idx, node.val) with (p, x); go left with [l, m); else: if node.idx > p, swap; go right with [m, r); recompute the sums on the way back. prod(l, r) at a node with interval [a, b): 0 if the node is missing or [a, b) does not meet [l, r); else the left part + (node.val if l <= node.idx < r) + the right part.
Views: tree '動的セグメント木 (添字:値、下は区間)' (nodes in creation order, parent = the node index of its parent or -1; label = `${idx}:${val}`; sub = `${l}-${r - 1}`; 'cur' for the node of this step, 'active' for the node created or written in this step, 'range' for the nodes whose value was added in a prod); list '値のある添字' (items `${idx}:${val}` sorted by idx); list '答え' (state done).
Steps: per set at [set] `set ${p} ${x}: 根から下りる。`; at [new] `区間 ${l}〜${r - 1} に頂点がないので、添字 ${p} の頂点を作る (値 ${x})。`; at [same] `頂点の添字が ${p} なので、値を ${x} にする。`; at [left] `${p} は左半分 (〜${m - 1}) に入るので左へ。` or, with a swap, `${p} は左半分 (〜${m - 1}) に入る。頂点の添字 ${i} の方が小さいので入れ替え、${i} を持って左へ。`; at [right] `${p} は右半分 (${m}〜) に入るので右へ。` or, with a swap, `${p} は右半分 (${m}〜) に入る。頂点の添字 ${i} の方が大きいので入れ替え、${i} を持って右へ。` (p is the index carried at that moment, i the node's index before the swap); per prod at [prod] `prod ${l} ${r}: 添字が [${l}, ${r}) に入る頂点の値 ${values joined with ' + ', or '0' if none} = ${s}。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of prod.

## 愚直解
input: { queries }. An array of 16 zeros; set writes a[p] = x, prod returns the sum of a[l..r-1]. Result: the answers.
