title: 巻き戻しのできる Union-Find
lead: まとめた操作を、新しいものから順に取り消せる Union-Find。経路圧縮をせず、変えたところを記録しておく。
source: DataStructure/rollback-union-find.hpp
complexity: まとめる・判定 O(log N), 取り消し O(1)

## 定義
ふつうの Union-Find の操作に加えて、「最後の unite を取り消す」ことができるデータ構造。取り消せるのは、いつも新しい操作からである。

経路圧縮をすると、1 回の操作でたくさんの親が変わり、元に戻すのが大変になる。そこで経路圧縮はせず、小さい木を大きい木の下につなぐ工夫 (union by size) だけを使う。これだけでも木の高さは log N 以下になる。1 回の unite で変わるのは、つないだ根の親と、大きい方の大きさだけなので、つないだ根をスタックに記録しておけば、O(1) で戻せる。

## 疑似コード
init|par[v] ← v, size[v] ← 1, 履歴を空にする
|
|まとめる(u, v):
find|    根 a, b まで親をたどる (つなぎ直さない)
same|    a = b なら: 履歴に「なし」を積む
link|    小さい方の根 b を a の子にし、size[a] を増やして、履歴に b を積む
|
|取り消す:
undo|    履歴から b を取り出す。b を根に戻し、size を元に戻す
|
|同じか(u, v):
query|    根が同じかを答える

## 用語
履歴: つないだ根を積んだスタック。新しい順に取り出す。
オフラインの動的連結性: 辺が足されたり消えたりするときの連結性の問題。時間の区間に分けて、このデータ構造で戻しながら解く。

## 凡例
node done: 根 (色はグループ)
node range: 根までたどった道
edge now: いまつないだ辺

## 問題
- [Library Checker - Persistent UnionFind](https://judge.yosupo.jp/problem/persistent_unionfind) 質問を木に並べ替えて、戻しながら解く
- [ABC302 Ex - Ball Collector](https://atcoder.jp/contests/abc302/tasks/abc302_h) 木を DFS しながら戻す

## 実装
Input text: first line N (1..12), then operations 'unite u v', 'same u v' and 'undo' (0-indexed). Split off the first non-blank line and parse it yourself (Viz.fail('1 行目に頂点数 N (1〜12) を書いてください')), then Viz.parseQueries(rest, { forms: ['unite u v', 'same u v', 'undo'], maxQ: 16 }). Check 0 <= u, v < N else Viz.fail(`頂点の番号は 0 以上 ${N - 1} 以下にしてください`); an undo without a unite to undo: Viz.fail('取り消す unite がありません'). parse returns { n, queries }. inputHelp: 1 行目に頂点数 N (12 まで)。2 行目から「unite u v」「same u v」「undo」(最後の unite を取り消す) を 1 行ずつ (0 から数える)。
Presets: 基本の例 (8 / unite 0 1 / unite 2 3 / unite 1 3 / same 0 2 / undo / same 0 2 / unite 4 5 / unite 5 3 / same 4 2 / undo / undo / same 4 5); 全部戻す (5 / unite 0 1 / unite 1 2 / unite 2 3 / unite 3 4 / undo / undo / undo / undo); まとめなかった回も戻す (6 / unite 0 1 / unite 1 2 / unite 2 0 / undo / same 0 2 / undo / same 0 2).
Random: N = 8, 10 operations: unite (about half, u != v), same, and undo only if there is something to undo.
When the sizes are equal, the root of u stays the root.
Views: tree 'グループの木' (node v has parent par[v] or -1 for a root; sub = size for roots, null otherwise; roots 'done' with group = v % 8, else 'range' if it is on a path walked in this step; edgeState 'now' for the edge made in this step); list '履歴 (右が新しい)' (items `${b}→${a}` or 'なし'); list '答え' (はい / いいえ, state done).
Steps: first at [init] `${n} 個の頂点が、それぞれ 1 つのグループ。履歴は空。`; unite one step after the change at [find, link] `unite ${u} ${v}: 根は ${a0} と ${b0}。大きさが ${big} 以下の ${b} を ${a} の子にし、履歴に積む。` (a0, b0 = roots of u and v, b = the root that was attached, big = the size of a before) or at [find, same] `unite ${u} ${v}: 根はどちらも ${a}。何も変わらないが、履歴に「なし」を積む。`; undo at [undo] `履歴から ${b} を取り出し、${a} から切り離して根に戻す。` or `履歴から「なし」を取り出す。何も変わらない。`; same at [query] `same ${u} ${v}: 根は ${a} と ${b} なので、` followed by `同じグループ。` or `別のグループ。`; last at [] `全部の操作が終わった。`
Result: the array of booleans for the same operations.

## 愚直解
input: { n, queries: [{ kind: 'unite' or 'same', args: [u, v] } or { kind: 'undo', args: [] }] }. Keep a stack of edges: unite pushes [u, v] (always), undo pops the last one, same answers by BFS over the edges on the stack. Result: array of booleans for the same operations.
