# LowLink (橋・関節点・二重辺連結成分)

コード: [`Graph/lowlink.hpp`](../../Graph/lowlink.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC075 C - Bridge](https://atcoder.jp/contests/abc075/tasks/abc075_c)
- [ ] [Library Checker: Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components)

## 説明

無向グラフの橋 (取り除くと連結成分が増える辺) と関節点 (取り除くと連結成分が増える頂点) を DFS の ord / low で求める。橋を除いた連結成分 (二重辺連結成分) も求められる。

## 使い方

- `LowLink<T> lk(g)`: `Graph<T>` の無向グラフ g から計算する。O(V + E)
- `lk.bridges`: 橋の `Edge<T>` の列。`idx` で入力の辺番号が分かる。
- `lk.is_bridge[idx]`: 辺番号 idx の辺が橋か。
- `lk.articulation`: 関節点 (昇順)。
- `lk.two_edge_components(g)`: 各頂点の二重辺連結成分の番号 (0 から)。O(V + E)
- `lk.ord`, `lk.low`: DFS の訪問順と lowlink。

## 注意

- `add_edge` で作った無向グラフに使う。親への辺は頂点ではなく辺番号で区別しているので、多重辺は橋にならない。
- 自己ループがあってもよい。非連結でもよい。
- 二重頂点連結成分 (関節点で分ける分解) は入っていない。
- 非再帰なので深いグラフでもスタックは溢れない。

## テスト

[`test/lowlink/`](../../test/lowlink/) にジェネレータ・解答・愚直解がある。愚直解は辺や頂点を 1 つずつ消して連結成分を数える。多重辺・自己ループ・非連結を含む。
