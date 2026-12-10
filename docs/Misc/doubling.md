# ダブリング (関数グラフ)

コード: [`Misc/doubling.hpp`](../../Misc/doubling.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC167 D - Teleporter](https://atcoder.jp/contests/abc167/tasks/abc167_d) (`jump(0, K)`)
- [ ] [ABC241 E - Putting Candies](https://atcoder.jp/contests/abc241/tasks/abc241_e) (頂点を X mod N、重みを A にして `jump_sum`)
- [ ] [ABC179 E - Sequence Sum](https://atcoder.jp/contests/abc179/tasks/abc179_e) (頂点を A mod M、重みを A にして `jump_sum`)

## 説明

各頂点の行き先が 1 つに決まるグラフ (関数グラフ) で、2^b 回進んだ先の表を作っておき、k 回進んだ先を O(log k) で求める。進むときの重みの和も同時に持てる。行き先の条件が単調なら、条件を満たしたまま進める最大の回数を二分探索のように求められる。

## 使い方

- `Doubling d(nxt, max_k, w = {})`: v から nxt[v] へ進む。max_k 回までの移動を扱う。w を渡すと v から進むときの重み w[v] の和も持つ。O(N log max_k)
- `d.jump(v, k)`: v から k 回進んだ先 (0 <= k <= max_k)。O(log k)
- `d.jump_sum(v, k)`: `{行き先, 重みの和}` (w を渡したときだけ)。O(log k)
- `d.max_step(v, ok)`: v から i 回進んだ先 u について `ok(u)` が i = 0, 1, ..., k で全て true となる最大の k (max_k 以下)。ok は一度 false になったらその先もずっと false であること。O(log max_k)

## 注意

- 表の大きさは N × (max_k のビット数)。N = 2 × 10^5、max_k = 10^18 で `int` の表が 48 MB、重み付きならさらに 96 MB。
- 重みの和のオーバーフローは見ていない。
- 木の LCA や祖先へのジャンプには `Graph/lca.hpp` を使う。

## テスト

[`test/doubling/`](../../test/doubling/) にジェネレータ・解答・愚直解がある。愚直解は、周期に入るまで 1 歩ずつ進めて残りを周期で割る方法と、1 歩ずつの `max_step`。max_k が 0 から 2^63 近くまでのケースを含む。
