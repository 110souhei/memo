# Aho-Corasick 法

コード: [`String/aho-corasick.hpp`](../../String/aho-corasick.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Aho Corasick](https://judge.yosupo.jp/problem/aho_corasick) (トライと失敗リンクそのもの)
- [x] [ABC362 G - Count Substring Query](https://atcoder.jp/contests/abc362/tasks/abc362_g) (`count_each`)
- [ ] [ABC268 Ex - Taboo](https://atcoder.jp/contests/abc268/tasks/abc268_h) (`next` で進み、`cnt[v] > 0` なら貪欲に切る)

## 説明

複数のパターンでトライを作り、失敗リンク (今の頂点が表す文字列の、トライにある最長の真の接尾辞) を BFS で張る。テキストを 1 文字ずつ読んでオートマトンを進めると、全パターンの出現を O(|t|) で数えられる。

## 使い方

- `AhoCorasick<K, BASE> ac;`: 文字は `BASE` から `BASE + K - 1` まで (既定は `'a'` から 26 文字)
- `ac.add(s)`: パターン s を足し、その番号 (0 から) を返す。O(|s|)
- `ac.build()`: 失敗リンクと遷移表を作る。`add` をすべて終えてから 1 回呼ぶ。O(K × 頂点数)
- 以下は `build` 後に使う。
  - `ac.next(v, ch)`: 頂点 v から文字 ch で進んだ先。根は 0
  - `ac.cnt[v]`: 頂点 v まで読んだときに終わるパターンの個数 (失敗リンクの先で終わるものも含む)
  - `ac.count(t)`: t の中のパターンの出現回数の合計。O(|t|)
  - `ac.count_each(t)`: パターンごとの t の中の出現回数 (`add` した順)。O(|t| + 頂点数)
  - `ac.fail[v]`, `ac.order` (BFS 順の頂点。根は含まない), `ac.pat_node[i]` (パターン i の終点)

## 注意

- 同じパターンを複数回 `add` すると別々に数える。
- `cnt` と出現回数は `long long`。
- 頂点ごとに `array<int, K>` を持つので、メモリは 4K × 頂点数 バイト。

## テスト

[`test/aho-corasick/`](../../test/aho-corasick/) にジェネレータ・解答・愚直解がある。愚直解はパターンごとに全位置で比べる。空のテキストを含む。
