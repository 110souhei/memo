title: 永続 Union-Find
lead: 併合のたびに新しい版を作り、昔の版も残す。書き換えるのは 2 か所だけなので、残りは前の版と共有できる。
source: DataStructure/persistent-union-find.hpp
complexity: 1 操作あたり O(log^2 N)

## 定義
Union-Find を、過去のどの版からでも続けられるようにする。unite(k, u, v) は版 k をもとに u と v を併合した新しい版を作り、same(k, u, v) は版 k で u と v が同じ集合かを答える。版 0 は全員がばらばらの状態とする。

親の配列を永続配列 (木の形で持ち、書き換えた場所への道だけを作り直す配列) にすれば、版ごとに全部を写さなくてよい。経路圧縮をすると書き換える場所が増えるので、使わない。その代わり、必ず小さい集合の根を大きい集合の根につなぐ。すると木の深さは O(log N) になり、根を探すのに永続配列を O(log N) 回読むだけで済む。

1 回の併合で書き換えるのは、つないだ根の親と、つながれた根の大きさの 2 か所だけである。

## 疑似コード
find|find(k, x): 版 k の親を、根に着くまでたどる (書き換えない)
unite|unite(k, u, v): 版 k で u と v の根 x, y を探す
merge|  大きさが小さい方の根を、大きい方の根につなぎ、新しい版にする
noop|  根が同じなら、版 k と同じ中身の版を作る
same|same(k, u, v): 版 k で u と v の根が同じかを答える

## 用語
版: ある操作を終えた時点の、データ構造の状態。
永続: 新しい版を作っても、古い版がそのまま使えること。

## 凡例
node cur: 質問の 2 頂点 / もとにした版
node active: 根までたどった頂点
node done: 新しくつながった根 / 新しい版
cell active: 新しい版で書き換えた場所
cell range: もとにした版 (質問では、聞かれた版)

## 問題
- [Library Checker - Persistent UnionFind](https://judge.yosupo.jp/problem/persistent_unionfind) そのまま解ける

## 実装
Input text: the first line is n (2..9), then 1..10 queries "unite k u v" or "same k u v" (k = a version number that already exists, 0 <= u, v < n, u != v). Only unite creates a version; the versions are numbered 0, 1, 2, ... in the order of creation. Write the parser yourself with Viz.fail: 1 行目に頂点数を書いてください (2〜9) / 質問は「unite k u v」か「same k u v」の形にしてください / 版 ${k} はまだありません / 頂点は 0〜${n - 1} の違う 2 つにしてください / 質問は 1〜10 個にしてください. parse returns { n, queries: [{ kind, args: [k, u, v] }] }. inputHelp: 1 行目に頂点数 (2〜9)、続けて「unite k u v」(版 k から新しい版を作る)「same k u v」を 1 行ずつ (10 行まで)。
Presets: 基本の例 (6 / unite 0 0 1 / unite 1 2 3 / unite 2 0 2 / same 3 1 3 / unite 1 1 4 / same 4 4 0 / same 4 2 3 / same 2 2 3); 枝分かれ (5 / unite 0 0 1 / unite 0 1 2 / unite 0 3 4 / unite 3 0 3 / same 1 0 1 / same 4 0 4 / same 2 0 1); もう同じ集合 (4 / unite 0 0 1 / unite 1 1 0 / same 2 0 1).
Random: n = 7; 5 unites and 4 sames in a random order starting with 2 unites, k a random existing version.
Data: ver[k] = an array with the parent for a non-root and -(size) for a root; unite copies the array of version k and changes 2 entries (show only these as changed). x = root of u, y = root of v; if size(x) < size(y) swap them; then par[y] = x, size of x += size of y.
Views: tree 'Union-Find の森' (n nodes, label = the vertex; the version named in the step: version k in a find step, the new version in a merge / noop step; parent as in this version; sub of a root = `${size}個`, null for the others; u and v 'cur', the vertices on their paths to the root 'active' (added), after a merge the newly connected root y 'done' (added)); table '版ごとの親 (根は −大きさ)' (head 0..n-1, rows `版 ${k}` for every version so far; the row of the version used in the step 'range', in a merge step the 2 changed cells of the new row 'active'); tree '版の木' (one node per version, label = the number, parent = the version it was made from, -1 for version 0; the version used 'cur', the new version 'done cur'); list '答え'.
Steps: first at [] `版 0: ${n} 個の頂点がばらばらにある。`; unite: at [unite, find] `unite ${k} ${u} ${v}: 版 ${k} で、${u} の根は ${ru}、${v} の根は ${rv}。`, then at [merge] `小さい方の根 ${y} を ${x} につないで、版 ${new} にする。書き換えたのは 2 か所だけ。` or at [noop] `根が同じなので、版 ${k} と同じ中身の版 ${new} を作る。`; same: at [same, find] `same ${k} ${u} ${v}: 版 ${k} で、${u} の根は ${ru}、${v} の根は ${rv}。${'同じ集合。' or '違う集合。'}`; last at [] `全部の質問に答えた。版は ${number of versions} 個。`
Result: the answers of the same queries as booleans.

## 愚直解
input: { n, queries: [{ kind, args: [k, u, v] }] }. versions[0] = an empty list of edges; unite k u v pushes a new version = versions[k] plus the edge (u, v); same k u v = whether v can be reached from u by BFS over the edges of versions[k]. Result: the array of the booleans of the same queries.
