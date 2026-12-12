# 三重辺連結成分分解

コード: [`Graph/three-edge-connected-components.hpp`](../../Graph/three-edge-connected-components.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Three-Edge-Connected Components](https://judge.yosupo.jp/problem/three_edge_connected_components) (`size()` と `groups` をそのまま出力する)

## 説明

無向グラフの頂点を三重辺連結成分に分ける。頂点 u と v が同じ成分になるのは、辺をどの 2 本 (以下) 取り除いても u と v が互いに行き来できるとき。辺を共有しない u-v パスが 3 本以上あることと同じ。

Tsin の方法を使う。DFS 1 回の中で、塊から出る辺が 2 本以下になった頂点を 1 つの成分として確定し、それ以外を祖先の頂点に吸収していく。決定的で、乱数のハッシュは使わない。O(N + M)。

## 使い方

- `ThreeEdgeConnectedComponents<T> t(g)`: `Graph<T>` (`add_edge` で作った無向グラフ) から計算する。O(N + M)
- `t.build(g)`: 計算し直す
- `t.size()`: 成分の個数
- `t.comp[v]`, `t[v]`: 頂点 v の成分番号。番号は 0 から、成分の最小の頂点の順
- `t.groups[i]`: 成分 i の頂点の列 (昇順)
- `t.same(u, v)`: u と v が同じ成分か。O(1)

## 注意

- 成分の頂点だけを残した部分グラフが連結とは限らない。成分の外の頂点を通るパスも数えるため (例: K_{2,3} の 2 頂点の側は同じ成分になるが、その間に辺はない)。
- 多重辺は辺番号 `idx` で区別し、本数の分だけ数える。3 本の多重辺で結ばれた 2 頂点は同じ成分になる。
- 自己ループは無視する。非連結でもよい。孤立点は 1 頂点の成分になる。
- 非再帰なので、深いグラフでもスタックは溢れない。
- 手元で N = M = 2 × 10^5 (Library Checker の上限) のとき 0.05 秒以下、N = M = 5 × 10^5 のとき 0.35 秒以下 (パス、閉路、スター、ランダムなど。グラフの構築と入出力は除く)。

## テスト

[`test/three-edge-connected-components/`](../../test/three-edge-connected-components/) にジェネレータ・解答・愚直解がある。愚直解は 2 本以下の辺の組をすべて取り除いて連結性を調べ、いつも同じ連結成分に残る頂点をまとめる。解答側では `comp` と `groups` が食い違わないことも確かめる。N = 1、辺なし、自己ループだけ、多重辺 (1〜3 本で結んだパスと閉路)、非連結、スター、弦のある閉路、辺を細分したグラフを含む。
