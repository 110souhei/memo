title: Level Ancestor (はしご法)
lead: 木を「一番深くまで続く道」に分け、各道の上に同じ長さのはしごを伸ばす。2^i 個上へ飛んでから、はしごを上れば k 個上の祖先に着く。
source: Graph/level-ancestor.hpp
category: Tree
complexity: 前計算 O(N log N)、質問 O(1)

## 定義
根付き木で、頂点 v の k 個上の祖先を答える。親を 1 つずつたどると O(k)、ダブリングでも O(log k) かかる。

各頂点で、一番深くまで続く子を同じ道にして、木を長い道に分ける (長い道への分解)。長さ L の道について、道の上端からさらに L 個上までの祖先を道の上に足した配列 (はしご) を持つ。2^i ≤ k < 2^(i+1) のとき、まずダブリングの表で 2^i 個上の頂点 u に飛ぶ。u の下には 2^i 個以上の頂点が続いているので、u を含む道は長さが 2^i 以上で、そのはしごは u から 2^i 個以上上まで届く。残りの k − 2^i < 2^i 個は、はしごを上るだけでよい。

## 疑似コード
decompose|各頂点で一番深くまで続く子を同じ道にして、長い道に分ける
ladder|長さ L の道ごとに、上端からさらに L 個上までの祖先を足して、はしごにする
doubling|ダブリングの表 (2^j 個上の祖先) を作る
query|la(v, k): k = 0 なら v。そうでなければ 2^i ≤ k < 2^(i+1) となる i を求める
jump|  2^i 個上の頂点 u に飛ぶ
climb|  u の道のはしごで、残りの k − 2^i 個を上る

## 用語
長い道への分解: 各頂点から、一番深い葉までの距離が最大の子を選んでつないだ道に、木を分けること。

## 凡例
node done: 長い道 (色で区別)
node cur: 質問の頂点 v
node active: 飛んだ先 u と答え
node range: 使うはしご
cell done: はしごのうち道そのものの部分 (色は道)
cell range: 使うはしご
cell active: 答え

## 問題
- [Library Checker - Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) u から v への道の k 番目の頂点 (LCA と k 個上を使う)
- [ABC267 F - Exactly K Steps](https://atcoder.jp/contests/abc267/tasks/abc267_f) 木の直径の端から k 個上の祖先を求める

## 実装
Input: line 1 = the parents p_1 .. p_{N-1} of the vertices 1..N-1 (vertex 0 is the root, p_i < i); then the queries "la v k": Viz.parseQueries(text, { forms: ['la v k'], array: { min: 1, max: 11, lo: 0, hi: 10 }, maxQ: 5 }); check p_i < i with Viz.fail(`頂点 ${i} の親は ${i - 1} 以下にしてください`), 0 ≦ v < N (`v は 0 以上 ${N - 1} 以下にしてください`), 0 ≦ k ≦ 11 ('k は 0〜11 にしてください'). parse returns { parent: [-1, p_1, ..., p_{N-1}], queries }. inputHelp: 1 行目に頂点 1, 2, ... の親を並べる (根は 0、親は自分より小さい番号、12 頂点まで)。2 行目から「la v k」(v の k 個上の祖先) を 1 行ずつ。
Presets: 基本の例 (0 0 1 1 3 3 5 6 2 7 / la 10 4 / la 8 3 / la 9 1 / la 4 0); 一本道 (0 1 2 3 4 5 6 7 / la 8 5 / la 8 8 / la 5 7); ほうき (0 1 2 3 3 3 3 / la 7 3 / la 6 4).
Random: N = 11, the parent of vertex i random in max(0, i - 3) .. i - 1; 3 queries with random v and k in 0..depth(v) + 1.
Long paths: height h[v] = 1 + max h of the children (a leaf has 1); the long child = the child with the largest h (ties: the smaller index). The paths are numbered in DFS preorder of their top vertex (children in index order). The ladder of a path with top t and L vertices: the up to L ancestors of t (farthest first, stopping at the root), followed by the path from t downward. Doubling: up[j][v] = the 2^j-th ancestor or -1, j = 0..J with 2^J <= N - 1.
Query: if k > depth(v): the answer is -1. If k = 0: v. Otherwise i = floor(log2 k), u = up[i][v]; the answer is the vertex k - 2^i positions before u in the ladder of u's path.
Views: tree '木' (nodes = the vertices with the input parents; label = the vertex; 'done' with group = (path index) % 8 from the decompose step on; in a query step: v 'cur', u and the answer 'active', the vertices of the ladder used 'range' (instead of 'done')); table 'はしご' (filled from the ladder step on: one row per path named `道 ${p}`, cells = the ladder vertices from the top (the farthest ancestor) downward; the cells of the path itself 'done' with group = p % 8; in a climb step the row of the ladder used 'range' and the answer cell 'active'); list '答え'.
Steps: first at [decompose] `長い道に分ける: ${paths as vertex lists joined with '-', joined with '、'}。`; at [ladder] `各道の上端から、道の長さだけ上の祖先まで伸ばしてはしごにする。`; at [doubling] `2^j 個上の祖先の表を作る (j = 0〜${J})。`; per query: k = 0 at [query] `la ${v} 0: ${v} 自身。`; k > depth at [query] `la ${v} ${k}: ${v} の深さは ${d} なので、${k} 個上の祖先はない。`; otherwise at [query, jump] `la ${v} ${k}: 2^${i} = ${2^i} ≤ ${k} なので、まず ${2^i} 個上の ${u} に飛ぶ。` and then at [climb] `${u} の道のはしごで、残り ${k - 2^i} 個上ると ${ans}。`; last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { parent, queries }. For la v k, move to the parent k times; if the root's parent (-1) is reached, the answer is -1. Result: the answers.
