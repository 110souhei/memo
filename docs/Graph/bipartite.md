# 二部グラフ判定

コード: [`Graph/bipartite.hpp`](../../Graph/bipartite.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC327 D - Good Tuple Problem](https://atcoder.jp/contests/abc327/tasks/abc327_d)
- [ ] [ABC282 D - Make Bipartite 2](https://atcoder.jp/contests/abc282/tasks/abc282_d) (連結成分ごとの色の個数を数える)

## 説明

無向グラフを、辺の両端が違う色になるように 2 色で塗れるか判定し、塗れるなら塗り方を返す。

## 使い方

- `bipartite_coloring(g)`: `Graph<T>` の無向グラフ g の塗り分け (各頂点 0 か 1) の `vector<int>`。二部グラフでなければ空。O(V + E)

## 注意

- 連結成分ごとに、番号の最も小さい頂点を色 0 にする。
- 自己ループがあると二部グラフではない。
- 頂点数 0 のときも空を返す。

## テスト

[`test/bipartite/`](../../test/bipartite/) にジェネレータ・解答・愚直解がある。愚直解は 2^n 通りの塗り分けを全部試す。返った塗り分けが正しいかは解答側で確かめる。
