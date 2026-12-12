# 最大独立集合 (分枝限定)

コード: [`Graph/maximum-independent-set.hpp`](../../Graph/maximum-independent-set.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Maximum Independent Set](https://judge.yosupo.jp/problem/maximum_independent_set) (そのまま)
- [ ] [CODE THANKS FESTIVAL 2017 G - Mixture Drug](https://atcoder.jp/contests/code-thanks-festival-2017-open/tasks/code_thanks_festival_2017_g) (混ぜられない組を辺にする。N <= 40)
- [ ] [ABC002 D - 派閥](https://atcoder.jp/contests/abc002/tasks/abc002_4) (最大クリークなので、補グラフの最大独立集合)

## 説明

どの 2 頂点も隣り合わない頂点の集合のうち、最大のものを 1 つ求める。補グラフに使うと最大クリーク、返した頂点以外を取ると最小頂点被覆になる。

次の分枝限定で、分岐の数は O(1.381^N)。

- 次数 1 以下の頂点は取る
- 残りの次数がすべて 2 なら閉路の和なので、どれか 1 頂点を取る
- それ以外は次数最大 (3 以上) の頂点を取るか取らないかで分岐する。残りを全部取っても今の最大を超えないなら打ち切る

## 使い方

- `maximum_independent_set(g)`: `Graph<T>` (無向、0-indexed) の最大独立集合の頂点の列 (昇順)
  - 自己ループのある頂点は独立集合に入れない。そういう頂点しかなければ空を返す
  - 多重辺があってもよい

## 注意

- ビットマスクが `unsigned long long` なので N <= 64。計算量の保証があるのは N <= 40 程度まで。
- 再帰の深さは N 以下。
- 二部グラフなら、最大マッチングから多項式時間で求まる。重み付きには対応しない。
- 手元で N = 40 のランダムグラフ 20000 個 (密度 0〜100%) が、1 個あたり最大 0.09 ミリ秒。小さい完全グラフを並べた分岐の多いグラフでも 0.5 ミリ秒。

## テスト

[`test/maximum-independent-set/`](../../test/maximum-independent-set/) にジェネレータ・解答・愚直解がある。愚直解は頂点の部分集合をすべて調べる。解答側では、返した列が昇順で独立集合になっているかを確かめ、大きさを出力する。頂点なし、N = 1、辺なし、自己ループ、多重辺、完全グラフ、パス、スター、閉路を含む (N <= 20。`gen` の第 2 引数で上限を変えられる)。
