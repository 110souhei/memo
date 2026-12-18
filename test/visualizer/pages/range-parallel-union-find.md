title: 区間を並べて併合する Union-Find
lead: 「a 以降の k 個と b 以降の k 個を順に併合する」を、長さ 2^j の区間の併合 2 回に直す。段ごとに Union-Find を持ち、むだな併合をしない。
source: DataStructure/range-parallel-union-find.hpp
complexity: O(N log N α(N) + Q)

## 定義
N 個の頂点について、「i = 0, 1, ..., k − 1 のそれぞれで a + i と b + i を併合する」という操作を何回も行う。k 組を全部併合すると、1 回に O(k) かかる。

段 j の Union-Find では、頂点 x が「x から始まる長さ 2^j の区間」を表す。段 j で x と y が同じ集合なら、2 つの区間の同じ位置の頂点どうしは、もう全部併合済みとする。

操作 (a, b, k) では、2^j ≤ k となる最大の j をとり、段 j で (a, b) と (a + k − 2^j, b + k − 2^j) を併合する (重なってもよい)。段 j の併合では、もう同じ集合なら何もしない。違えば併合し、区間を半分に分けて、段 j − 1 の (a, b) と (a + 2^(j−1), b + 2^(j−1)) の併合に進む。

どの段でも、本当に併合が起きるのは N − 1 回以下なので、合計は O(N log N) 回で済む。

## 疑似コード
cover|unite(a, b, k): 2^j ≤ k となる最大の j をとり、段 j の (a, b) と (a + k − 2^j, b + k − 2^j) を併合する
skip|merge(j, a, b): 段 j で a と b が同じ集合なら、何もしない
join|  違えば段 j で併合する
half|  j > 0 なら、半分ずつの 2 組を段 j − 1 で併合する
end|段 0 が、ふつうの Union-Find になる

## 用語
段 j: 長さ 2^j の区間どうしの「併合済み」を覚える Union-Find。

## 凡例
cell active: いま併合した集合
cell cur: いま見ている 2 つ
cell done: 併合する 2 つの区間 (同じ色と番号の頂点どうしを併合する)
cell range: 次に見る組

## 問題
- [Library Checker - Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) 併合が起きるたびに、成分の和と答えを直す
- [ABC349 G - Palindrome Construction](https://atcoder.jp/contests/abc349/tasks/abc349_g) 回文の条件で等しくなる文字をまとめ、前から決める

## 実装
Input text: the first line is n (2..12), then 1..6 lines "unite a b k" (k >= 1, 0 <= a, b, a + k <= n, b + k <= n, a != b). Write the parser yourself with Viz.fail: 1 行目に頂点数を書いてください (2〜12) / 操作は「unite a b k」の形にしてください / a と b は違う数にしてください / a + k と b + k は ${n} 以下、k は 1 以上にしてください / 操作は 1〜6 個にしてください. parse returns { n, queries: [[a, b, k], ...] }. inputHelp: 1 行目に頂点数 (2〜12)、続けて「unite a b k」(a+i と b+i を i = 0〜k-1 で併合) を 1 行ずつ (6 行まで)。
Presets: 基本の例 (10 / unite 0 5 4 / unite 1 6 3 / unite 2 3 2); 重なる区間 (9 / unite 0 2 6 / unite 1 3 5); 全部つながる (8 / unite 0 1 7 / unite 0 4 4).
Random: n = 10; 3 operations with random k in 2..5 and random valid a != b.
Levels j = 0..J with 2^J <= n; level j has the elements 0..n - 2^j. A Union-Find per level; the representative shown is the smallest element of the set.
merge(j, a, b) recursively: the first half (a, b) first, then (a + h, b + h) with h = 2^(j-1). The two merges of cover: the first one, then the second one (only one if k = 2^j).
Views: table '段ごとの代表' (head 0..n-1, rows `段 ${j} (長さ ${2^j})` for j = J down to 0; cell = the representative of the set of x at level j, null for x > n - 2^j; in a merge step the cells a and b of row j 'cur', after a real merge all cells of the united set in row j 'active' (added)); table '併合する 2 つの区間 (同じ番号どうし)' (head 0..n-1, rows 'a 側' and 'b 側': the cells a..a+len-1 and b..b+len-1 show 0, 1, 2, ... and are 'done' with group = this number, null elsewhere; len = k in a cover step, 2^j in a merge step; all null in the first and the last step); list '残りの組' (the stack of the merges still to do as `段 ${j}: (${a}, ${b})`, the next one first; the next one 'range'); list '起きた併合' (one item: the number of real merges so far).
Steps: first at [] `${n} 個の頂点がばらばらにある。`; per operation at [cover] `unite ${a} ${b} ${k}: 長さ ${2^j} の組 (${a}, ${b}) と (${a2}, ${b2}) で覆う。段 ${j} で併合する。` (if k = 2^j: `unite ${a} ${b} ${k}: 長さ ${2^j} の組 (${a}, ${b}) を段 ${j} で併合する。`); per merge call: at [skip] `段 ${j}: ${a} と ${b} はもう同じ集合。何もしない。`, or after the union at [join, half] `段 ${j}: ${a} と ${b} を併合し、半分ずつの (${a}, ${b}) と (${a + h}, ${b + h}) を段 ${j - 1} へ。`, for j = 0 at [join] `段 0: 頂点 ${a} と ${b} を併合する。`; last at [end] `集合は ${count} 個: ${components as `{${elements joined with ', '}}` joined with ' '}。`
Result: the representatives (the smallest element of the set) of level 0 for every vertex.

## 愚直解
input: { n, queries: [[a, b, k], ...] }. Build an adjacency matrix with the edges a + i - b + i for i = 0..k-1 of every query; for every vertex find the smallest vertex that can be reached by BFS. Result: the array of these smallest vertices.
