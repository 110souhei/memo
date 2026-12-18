title: 根付き木の同型判定 (AHU)
lead: 子の番号の並びに番号をつけていくと、形が同じ部分木には同じ番号がつく。
source: Graph/tree-isomorphism.hpp
complexity: O(N log N)

## 定義
2 つの根付き木は、子の順番を入れ替えて同じ形にできるとき同型という。各頂点の部分木に「形の番号」をつけ、同じ形なら同じ番号、違う形なら違う番号になるようにしたい。

葉から順に、頂点 v の子の番号を小さい順に並べた列を作る。この列が初めて出てきたなら新しい番号をつけ、前に出てきたならその番号を使う。形が同じ部分木は子の番号の並びも同じになるので、同じ番号がつく。2 つの木が同型かは、根の番号が等しいかでわかる。

## 疑似コード
init|表 (子の番号の並び → 番号) は空
order|番号の大きい頂点から順に v を見る (子は親より番号が大きいので、子が先に決まる)
key|    v の子の番号を小さい順に並べた列を作る
new|    列が表になければ: 新しい番号をつけて表に加える
get|    v の番号 ← 表にあるその列の番号
end|同じ番号の頂点は、部分木の形が同じ

## 用語
同型: 子の順番を入れ替えて同じ形にできること。

## 凡例
node done: 番号が決まった頂点 (色は番号ごと)
node cur: いまの頂点
cell active: いまの頂点の子の番号の並び

## 問題
- [Library Checker - Rooted Tree Isomorphism Classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) このページと同じく、全部の部分木に形の番号をつける

## 実装
Input: Viz.parseArray(text, { min: 1, max: 14, lo: 0, hi: 13 }) = the parents of the vertices 1, 2, ... (n = length + 1; parent of i must be < i, else Viz.fail('頂点 i の親は i より小さい番号にしてください')). parse returns { parent: [-1, ...a] }. inputHelp: 頂点 1, 2, 3, ... の親を順に 1 行に書く (根は 0、親は自分より小さい番号、15 頂点まで)。
Presets: 基本の例 (0 0 0 1 1 2 3 3 6 6); 左右対称 (0 0 1 1 2 2); 一本道と枝 (0 1 2 0 4 4).
Random: 10 parents, parent of i random in max(0, i - 4)..i - 1.
Views: tree '木 (下の数字は形の番号)' (node sub = id when known; 'done' with group = id % 8 when known, plus 'cur' for v); list '表' (items `[${key joined with ', '}] → ${id}` in the order added; the entry used in this step 'cur'); list '子の番号の並び' (the key of this step).
Steps: first at [init] `表は空。番号の大きい頂点から見る。`; per vertex v = n - 1 down to 0 at [order, key, new] `頂点 ${v}: 子の番号を並べると [${key}]。表にないので、新しい番号 ${id} をつける。` or at [order, key, get] `頂点 ${v}: 子の番号を並べると [${key}]。表にあるので、番号は ${id}。` (an empty key is shown as []); last at [end] `部分木の形は ${k} 種類。`
Ids are 0, 1, 2, ... in the order of creation.
Result: for each vertex the smallest vertex number whose subtree has the same shape.

## 愚直解
input: { parent }. Canonical string of a subtree: '(' + the sorted canonical strings of the children joined + ')'. For each vertex, the smallest vertex with the same canonical string. Result: that array.
