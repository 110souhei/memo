# Suffix Automaton

コード: [`String/suffix-automaton.hpp`](../../String/suffix-automaton.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) (`count_distinct`)
- [ ] [Library Checker - Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) (`lcs` の長さと開始位置から a, b, c, d を出す)
- [ ] [ALPC I - Number of Substrings](https://atcoder.jp/contests/practice2/tasks/practice2_i) (`count_distinct`)
- [ ] [ABC362 G - Count Substring Query](https://atcoder.jp/contests/abc362/tasks/abc362_g) (`occurrences` を 1 回作り、各 T_i を `find` して出現回数を引く)

## 説明

文字列 S の部分文字列全体を受理する最小の DFA (接尾辞オートマトン) を、1 文字ずつ足しながらオンラインで作る。状態は endpos (終わりの位置の集合) が等しい部分文字列のまとまりで、状態数は |S| ≥ 2 で 2|S| - 1 以下。構築は O(K|S|) (遷移の配列のコピーと初期化の分。実質線形)。

状態 v は長さが `len[link[v]] + 1` 以上 `len[v]` 以下の部分文字列をまとめて表し、`link[v]` (suffix link) はそれより短い接尾辞の状態を指す。suffix link をたどった木で子の endpos を親に足すと、各部分文字列の出現回数が求まる。

異なる部分文字列の数、部分文字列判定、出現回数、別の文字列との最長共通部分文字列に使う。

## 使い方

- `SuffixAutomaton<K, BASE> sa;`: 空文字列の接尾辞オートマトン。文字は `BASE` から `BASE + K - 1` まで (既定は `'a'` から 26 文字)
- `SuffixAutomaton<K, BASE> sa(s);`: s で作る。状態の分のメモリを先に確保する。O(K|s|)
- `sa.extend(ch)`: 末尾に文字 ch を足す。償却 O(K)
- `sa.size()`: 状態数。根は 0、`sa.last` は S 全体を含む状態
- `sa.len[v]`, `sa.link[v]`, `sa.to[v][c]`: 状態 v の最長の文字列の長さ、suffix link (根は -1)、文字 `BASE + c` での遷移 (なければ -1)
- `sa.pos[v]`: 状態 v の文字列が S に最初に現れたときの終わりの位置 (0-indexed)。根は -1
- `sa.next(v, ch)`: 状態 v から文字 ch で進んだ先 (なければ -1)
- `sa.count_distinct()`: S の異なる部分文字列 (空は除く) の個数。O(状態数)
- `sa.find(t)`: t を読んだ先の状態。t が部分文字列でなければ -1。`find("")` は根。O(|t|)
- `sa.contains(t)`: t が S の部分文字列か。O(|t|)
- `sa.order_by_len()`: 状態を len の昇順に並べた列 (先頭は根)。計数ソートで O(状態数 + |S|)。逆順にたどると suffix link の木の葉から根への順になる
- `sa.occurrences()`: 状態ごとの出現回数 (endpos の大きさ)。t が部分文字列なら `occurrences()[find(t)]` が S での t の出現回数。根は |S|。非再帰で O(状態数 + |S|)
- `sa.lcs(t)`: t との最長共通部分文字列 `{長さ l, S での開始位置 i, t での開始位置 j}`。`S.substr(i, l) == t.substr(j, l)`。共通部分がなければ `{0, 0, 0}`。O(|t|)

## 注意

- 文字は `BASE` から `BASE + K - 1` の範囲である前提 (範囲外は確かめない)。`find`, `contains`, `lcs` に渡す文字列も同じ。
- 状態ごとに `array<int, K>` を持つので、|S| = 5 × 10^5、K = 26 で最大 10^6 状態、約 120 MB 使う。
- `occurrences` は `extend` するたびに作り直しになる (O(状態数))。全部足し終えてから 1 回呼ぶ。
- 手元で |S| = 5 × 10^5 (英小文字ランダム) の構築が 0.04 秒、`count_distinct` と `occurrences` が合わせて 0.005 秒、|t| = 5 × 10^5 の `lcs` が 0.03 秒。状態数が最大になる 2 文字ランダムで構築 0.07 秒。

## テスト

[`test/suffix-automaton/`](../../test/suffix-automaton/) にジェネレータ・解答・愚直解がある。愚直解は全ての部分文字列を set / map に入れて数える。比べるのは、`extend` しながらの各接頭辞の異なる部分文字列の数、全状態の (出現回数)^2 × (状態が表す文字列の数) の和 (= 異なる部分文字列ごとの出現回数の 2 乗の和)、クエリごとの `contains` と出現回数、`lcs` の長さ。`lcs` の位置は解答側で実際に一致するかを確かめる。空文字列、長さ 1、同じ文字ばかり、周期的な文字列、フィボナッチ文字列、空の t を含む。
