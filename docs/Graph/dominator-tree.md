# 支配木 (Lengauer-Tarjan)

コード: [`Graph/dominator-tree.hpp`](../../Graph/dominator-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Dominator Tree](https://judge.yosupo.jp/problem/dominatortree) (そのまま。root の値は root、行けない頂点は -1)

## 説明

有向グラフで、始点 root から v への全ての路が通る頂点を v の支配点という。v 以外で v に最も近い支配点 (直接支配点 idom) を親とすると木になる (支配木)。DFS 木の準支配点を経路圧縮つきの森で求める Lengauer-Tarjan 法で、O(M log N) で求める。「この頂点を壊すと root から行けなくなる頂点」などに使う。

## 使い方

- `dominator_tree(g, root)`: `Graph<T>` (有向、`add_d_edge`) の各頂点の直接支配点。`idom[root] = root`、root から行けない頂点は -1

## 注意

- 再帰しない (DFS と経路圧縮のどちらも)。
- 手元で N = 2 × 10^5、M = 4 × 10^5 で 0.08 秒。

## テスト

[`test/dominator-tree/`](../../test/dominator-tree/) にジェネレータ・解答・愚直解がある。愚直解は、各頂点 d を取り除いて root から BFS し、行けなくなる頂点を d が支配するとして、支配点の数が最も多い支配点を直接支配点にする。自己ループ・多重辺・行けない頂点を含む。
