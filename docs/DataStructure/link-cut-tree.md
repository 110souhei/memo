# Link-Cut Tree

コード: [`DataStructure/link-cut-tree.hpp`](../../DataStructure/link-cut-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) (値を ll の和に。加算は `set(p, get(p) + x)`、辺の付け替えは `cut` と `link`)
- [ ] [Library Checker - Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) (値を一次関数にし、op を「先に左、後で右」の合成に。`prod(u, v)` を x に当てる)
- [ ] [Library Checker - Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) (親と `link` してから `lca(u, v, 0)`)

## 説明

森を動的に管理する。辺の追加・削除、根の変更をしながら、2 頂点の連結判定、根を決めたときの LCA、頂点の値の更新、パス上の値の集約ができる。木を preferred path に分け、各パスを深さ順の splay 木で持つ。各操作は償却 O(log N)。

値はモノイド (型 S、結合 op、単位元 e) で、op と e は引数で渡す。根の変更でパスの向きが反転するので、逆順の集約も持つ。そのため op は可換でなくてよい。

## 使い方

- `LinkCutTree lct(n, op, e)` / `LinkCutTree lct(v, op, e)`: 頂点 0, ..., n - 1 の辺のない森を作る。値は e、または配列 v
  - `op(S, S) -> S`: 結合的な演算、`e`: その単位元
- `lct.link(u, v)`: 辺 u-v を張る。u と v は別の木にあること。O(log N)
- `lct.cut(u, v)`: 辺 u-v を切る。辺 u-v があること。O(log N)
- `lct.evert(v)`: v をその木の根にする。O(log N)
- `lct.connected(u, v)`: u と v が同じ木にあるか。O(log N)
- `lct.lca(u, v, r)`: r を根としたときの u と v の LCA。3 頂点が同じ木になければ -1。r がその木の根になる。O(log N)
- `lct.get(v)`: v の値。O(1)
- `lct.set(v, x)`: v の値を x にする。O(log N)
- `lct.prod(u, v)`: u から v へのパス上の値を u の側から順に結合したもの (`op(op(a_u, ...), a_v)`)。u と v は同じ木にあること。u が根になる。O(log N)

## 注意

- 前提 (別の木か、辺があるか、同じ木か) は確かめない。破ると壊れる。
- `link`、`cut`、`lca`、`prod` の後は根が変わる。決まった根で考えるときは、その都度 `lca(u, v, r)` のように根を渡す。
- 反転のため op の呼び出しは 2 倍になる。op が可換なら気にしなくてよい。
- splay は再帰しない (反転は根の側から明示的なスタックで下ろす)。
- 手元で N = Q = 2 × 10^5 の Dynamic Tree Vertex Set Path Composite 形式 (辺の付け替え・値の設定・パスの合成が 1/3 ずつ) で、入力の読み込み (scanf で約 0.5 秒) を除いて、ランダムな木で約 0.3 秒、パスから始めて約 0.5 秒。

## テスト

[`test/link-cut-tree/`](../../test/link-cut-tree/) にジェネレータ・解答・愚直解がある。愚直解は辺の集合を持ち、毎回 BFS でパス・連結性・根からの親を求める。和 (可換) と一次関数の合成 (可換でない) の 2 本を同じ操作で動かし、引数の向きを変えて呼ぶ。N = 1、同じ値ばかり、初めの森がパス・スター・ランダム・辺なしのケース、別の木の頂点を含む LCA・連結判定を含む。
