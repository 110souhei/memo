title: 永続セグメント木
lead: 値を変えるときに、根からその葉までの頂点だけを新しく作り、ほかは前の版と共有する。どの昔の版にも問い合わせられる。
source: DataStructure/persistent-segment-tree.hpp
complexity: 変更・取得とも O(log N)、変更 1 回で頂点が O(log N) 個増える

## 定義
過去の状態 (版) をすべて残したまま、新しい版を作れるデータ構造を永続データ構造という。セグメント木では、1 点を変えると値が変わる頂点は、根からその葉までの O(log N) 個だけである。そこで、その頂点だけをコピーして新しく作り、変わらない側の子は前の版の頂点をそのまま指す。新しい根が新しい版の根になる。

版ごとに根を覚えておけば、どの版でも普通のセグメント木と同じように区間の和を求められる。全体をコピーすると O(N) かかるところが、O(log N) で済む。

## 疑似コード
init|版 0: 数列からセグメント木を作る
set|set(版 v, i, x): 版 v の根から葉 i へ下る
copy|    通る頂点をコピーした新しい頂点を作る。もう一方の子は元の頂点を共有する
pull|    新しい頂点の値 ← 2 つの子の和
root|新しい根が、新しい版の根になる
sum|sum(版 v, l, r): 版 v の根から、普通のセグメント木と同じように和を求める

## 用語
版: ある時点での数列。set のたびに 1 つ増え、前の版も残る。
#番号: 頂点を作った順の番号。

## 凡例
node active: この操作で新しく作った頂点
node cur: いまの頂点
node done: 和に使った頂点
cell range: 和を求める区間

## 問題
- [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) 点を x の順に入れた版を作り、2 つの版の和の差
- [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) 先頭 i 個の値ごとの個数を版 i にする
- [ABC339 G - Smaller Sum](https://atcoder.jp/contests/abc339/tasks/abc339_g) 値の小さい順に入れた版で和を求める。問い合わせが逐次でも解ける

## 実装
Input: Viz.parseQueries(text, { forms: ['set v i x', 'sum v l r'], array: { min: 1, max: 8, lo: 0, hi: 9 }, maxQ: 6 }); every set creates the next version (1, 2, ...); check 0 <= v <= (latest version so far) else Viz.fail(`版は 0 以上 ${latest} 以下にしてください`), 0 <= i < N, 0 <= x <= 9 else Viz.fail('x は 0〜9 にしてください'), 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜9)。2 行目から「set v i x」(版 v の A[i] を x にした新しい版を作る) か「sum v l r」(版 v の A[l] から A[r-1] の和) を 1 行ずつ。版 0 が最初の数列。
Presets: 基本の例 (3 1 4 1 5 9 2 6 / set 0 2 7 / set 1 5 0 / sum 0 0 8 / sum 2 0 8 / set 0 7 9 / sum 3 4 8); 同じ版から 2 回 (1 2 3 4 / set 0 0 9 / set 0 3 9 / sum 1 0 4 / sum 2 0 4); 短い数列 (5 7 / set 0 1 2 / sum 1 0 2 / sum 0 1 2).
Random: 8 values 0..9, 4 queries: set or sum at random from a random existing version.
size = smallest power of two >= N; unused leaves hold 0. Node pool: { val, left, right }; version 0 is built bottom-up (ids in the order made: leaves first, then upwards). set copies the path recursively: the leaf gets x, the inner nodes on the way up get the sum.
Views: tree '見ている版の木 (下の数字は頂点の番号)' (the full tree of the version being read or built (for set: the new version as far as built, the not yet copied path nodes still from version v), heap order k = 1..2*size-1, node index k - 1, parent floor(k / 2) - 1; label = value, sub = `#${id}`; 'active' for nodes created in this operation, 'done' for nodes used whole in a sum, plus 'cur' for the node of this step); table '版の根' (head = versions 0..latest, row '根' = `#${id}`); table '見ている版の数列' (head 0..N-1; in a sum the cells l..r-1 'range').
Steps: first at [init] `版 0 を作る。頂点は ${count} 個。`; per set at [set] `set ${v} ${i} ${x}: 版 ${v} の根 #${r} から葉 ${i} へ下る。`; per copied node on the way down at [copy] `頂点 #${old} をコピーして #${new} を作る。` (for the leaf: `葉 #${old} をコピーして #${new} を作り、値を ${x} にする。`); per inner new node on the way up at [pull] `#${id} = ${left} + ${right} = ${sum}。`; at [root] `版 ${k} ができた。根は #${root}。新しく作った頂点は ${d} 個。`; per sum at [sum] `sum ${v} ${l} ${r}: 版 ${v} で A[${l}] から A[${r - 1}] の和は ${s}。`
Result: the array of the answers of the sum queries.

## 愚直解
input: { a, queries }. Keep a full copy of the array for every version; set v i x appends a copy of version v with a[i] = x; sum v l r sums version v. Result: the sum answers.
