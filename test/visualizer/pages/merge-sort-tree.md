title: Merge Sort Tree
lead: セグメント木の各頂点に、その区間の値をソートした列を持たせる。区間の中で x 未満の値の個数が、O(log² N) で数えられる。
source: DataStructure/merge-sort-tree.hpp
complexity: 前計算 O(N log N)、問い合わせ O(log² N)

## 定義
セグメント木の各頂点に、受け持つ区間の値を小さい順に並べた列を持たせたものを Merge Sort Tree という。各頂点の列は、2 つの子の列をマージ (マージソートの 1 段) すれば作れる。どの段も合わせて N 個なので、全体の大きさは O(N log N) である。

区間 [l, r) の中で x 未満の値の個数は、区間をセグメント木の O(log N) 個の頂点に分け、それぞれの列で二分探索した個数を足せばよい。

## 疑似コード
build|葉は 1 個の値。各頂点は 2 つの子の列をマージした列を持つ
query|count(l, r, x): 根から下る
out|    区間の外なら 0
in|    区間に全部入るなら: 持っている列を二分探索して、x 未満の個数
part|    一部だけ重なるなら: 2 つの子の答えの和

## 用語
マージ: 2 つのソート済みの列を、小さい順に 1 つの列にまとめること。

## 凡例
node active: いま作った頂点
node cur: いま見ている頂点
node done: 二分探索に使った頂点
cell range: 数える区間

## 問題
- [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) x 以下と x 未満の個数の差
- [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) 答えを二分探索する
- [ABC339 G - Smaller Sum](https://atcoder.jp/contests/abc339/tasks/abc339_g) 列の累積和も持たせる

## 実装
Input: Viz.parseQueries(text, { forms: ['count l r x'], array: { min: 1, max: 8, lo: 0, hi: 20 }, maxQ: 4 }); check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`), 0 <= x <= 21 else Viz.fail('x は 0〜21 にしてください'). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜20)。2 行目から「count l r x」(A[l] から A[r-1] の中で x 未満の値の個数) を 1 行ずつ。
Presets: 基本の例 (5 2 8 1 9 3 7 4 / count 1 6 5 / count 0 8 8 / count 3 5 2); 同じ値 (4 4 2 4 / count 0 4 4 / count 1 3 5); 短い数列 (7 3 5 / count 0 3 6 / count 2 3 5).
Random: 8 values 0..20, 2 queries.
size = smallest power of two >= N; leaves beyond N have empty lists. Node k = 1..2*size-1 covers [l, r) (heap order). Query recursively from the root, left child first; nodes completely outside are not a step of their own (add the key 'out' to the step of the parent if a child is outside).
Views: tree 'Merge Sort Tree (下は区間)' (nodes k = 1..2*size-1, node index k - 1, parent floor(k / 2) - 1; label = the list joined with ' ' (or '空'), sub = `[${l}, ${r})`; leaves have their lists from the first step, an inner node has '…' until it is built; 'active' for the node built in this step, in queries 'done' for the nodes searched, plus 'cur' for the node of this step); table '数列' (head 0..N-1; in a query the cells l..r-1 'range'); list '答え' (state done).
Steps: first at [build] `葉に値を 1 個ずつ置く。`; per inner node from k = size - 1 down to 1 at [build] `頂点 ${k}: [${left}] と [${right}] をマージして [${merged}]。` (lists joined with ' '); per query at [query] `count ${l} ${r} ${x}: A[${l}] から A[${r - 1}] の中で ${x} 未満の値を数える。`; per fully covered node at [in] `頂点 ${k} [${a}, ${b}) は全部入る。[${list}] を二分探索して、${x} 未満は ${c} 個。`; per partly covered node at [part] `頂点 ${k} [${a}, ${b}) は一部だけ重なるので、2 つの子を調べる。`; per query last at [query] `合わせて ${total} 個。`
Result: the array of the answers.

## 愚直解
input: { a, queries }. Count the values < x in a.slice(l, r). Result: the answers.
