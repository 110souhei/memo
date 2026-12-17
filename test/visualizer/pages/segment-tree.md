title: セグメント木
lead: 数列を半分ずつに分けた区間の値を木で持ち、1 点の変更と区間の最小値を、どちらも O(log N) で処理する。
source: segmenttree
category: DataStructure
complexity: 構築 O(N), 変更・区間取得 O(log N)

## 定義
数列に対して、1 点の値の変更と、区間 [l, r) の値をまとめたもの (最小値・最大値・和など) の取得をくり返し行うデータ構造。

数列の各要素を葉に置き、2 つの子の値をまとめたものを親に置いた完全二分木を作る。頂点 k の子は 2k と 2k + 1、親は k / 2 (切り捨て) である。1 点を変えたときに値が変わるのは、その葉から根までの O(log N) 個だけ。区間 [l, r) は、高々 2 log N 個の頂点が持つ区間をつなげたものになるので、その値をまとめればよい。

結合法則 (a·b)·c = a·(b·c) が成り立ち、単位元 (最小値なら ∞) がある演算なら、何でも載せられる。

## 疑似コード
build|葉 i + size に A[i] を置き、下から t[k] ← min(t[2k], t[2k+1])
|
|変更(p, x):
set|    k ← p + size, t[k] ← x
up|    k > 1 の間: k ← k / 2, t[k] ← min(t[2k], t[2k+1])
|
|最小値([l, r)):
lr|    l ← l + size, r ← r + size, ans ← ∞
left|    l < r の間: l が奇数なら ans ← min(ans, t[l]), l ← l + 1
right|        r が奇数なら r ← r - 1, ans ← min(ans, t[r])
half|        l ← l / 2, r ← r / 2
ret|    ans を返す

## 用語
size: 葉の個数。N 以上の最小の 2 のべき乗にし、余った葉には ∞ を置く。
単位元: まとめても相手を変えない値。min なら ∞、和なら 0。
[l, r): l 以上 r 未満。右端を含まない。

## 凡例
node cur: いま計算・確認している頂点
node active: 変更で更新した頂点
node done: 答えに使った頂点
cell range: 聞かれている区間

## 問題
- [ALPC J - Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_j) 区間の最大値と、木の上の二分探索
- [AOJ DSL_2_A - Range Minimum Query (RMQ)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_A) 1 点の変更と区間の最小値
- [Library Checker - Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) 順番を入れ替えられない演算 (関数の合成)
- [ABC185 F - Range Xor Query](https://atcoder.jp/contests/abc185/tasks/abc185_f) 区間の XOR

## 実装
Input: parseQueries forms ['set p x', 'min l r'], array { min 1, max 8, lo 0, hi 99 }, maxQ 6. Check: set 0 <= p < N else Viz.fail(`p は 0 以上 ${N - 1} 以下にしてください`), 0 <= x <= 99 else Viz.fail('x は 0〜99 にしてください'); min 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜99)。2 行目から操作を 1 行ずつ: 「set p x」は A[p] を x にする、「min l r」は A[l] から A[r-1] までの最小値。
Presets: 基本の例 (5 3 8 6 2 7 4 9 / min 1 7 / set 4 10 / min 2 6 / min 0 8); 端の区間 (4 1 3 9 5 6 2 8 / min 3 4 / min 5 8 / min 1 5); 葉が余る (7 2 5 9 4 / min 0 5 / set 1 8 / min 1 4).
Random: 8 values 0..30 and 4 random queries (both kinds).
size = smallest power of two >= N (at least 1).
Views: tree 't (頂点の番号は上から順)' (nodes of the array index 1..2*size-1 in order, node j has index k = j + 1, parent index floor(k / 2) - 1, root -1; label = the value or '∞', sub = `${k}`; states per operation: 'active' for vertices updated in this set, 'done' for vertices used in the answer of this min, plus 'cur' for the vertex looked at); table '数列 A' (head = indices 0..N-1, row A, cells l..r-1 of the current min query 'range'); list 'ans' (one item while a min query runs or has just finished, otherwise empty); list '答え' (state done, all answers so far).
Steps: at [build] `数列を葉に置き、下から順に 2 つの子の最小値を書く。`; set: at [set] `A[p] を x にする。葉は頂点 k。`, then for every ancestor at [up] `頂点 k: min(a, b) = c。`; min: at [lr] `区間 [l, r) の最小値を求める。葉の番号で L から R の手前まで。`; per level one step, after the update, with at containing 'left' if l was odd, 'right' if r was odd, and 'half' always: `l = L は奇数なので、頂点 L の値 v を使う。` and/or `r = R は奇数なので、頂点 R-1 の値 v を使う。` or, when both are even, `l = L, r = R は偶数なので、上の段に任せる。` and at the end ` ans = x。`; at [ret] `区間 [l, r) の最小値は x。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of the min queries.

## 愚直解
input: { a: integers, queries: [{ kind: 'set', args: [p, x] } or { kind: 'min', args: [l, r] }] }. Process them in order on a copy of the array; result: the array of the minimum of a[l..r-1] for every min query.
