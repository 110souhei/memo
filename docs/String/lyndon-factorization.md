# Lyndon 分解と最小の巡回シフト

コード: [`String/lyndon-factorization.hpp`](../../String/lyndon-factorization.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) (`lyndon_factorization` をそのまま出力)
- [ ] [ABC223 B - String Shifting](https://atcoder.jp/contests/abc223/tasks/abc223_b) (最小は `min_cyclic_shift`。最大は文字の符号を反転した `vector<int>` に使う)
- [ ] [ABC430 E - Shift String](https://atcoder.jp/contests/abc430/tasks/abc430_e) (A, B の最小の巡回シフトが一致すれば、開始位置の差を最小周期で割った余りが答え)

## 説明

Lyndon 語は、自分以外のどの巡回シフトよりも真に小さい列 (どの真の接尾辞よりも真に小さい、と同じ)。どの列も、Lyndon 語を辞書順で広義単調減少に並べた形にただ 1 通りに分解できる (Lyndon 分解)。

- Lyndon 分解を Duval の方法で O(N) で求める。最後の因子は、列の最小の接尾辞でもある。
- 辞書順最小の巡回シフトを O(N) で求める。円環状の列が回転で一致するかの判定や、標準形を作るのに使う。
- 全ての接頭辞について、最小の接尾辞を合わせて O(N) で求める。
- 長さ n 以下の Lyndon 語を辞書順に列挙する。長さが n の約数のものをつなげると、k 種類の文字の長さ n の列が巡回的に 1 回ずつ現れる長さ k^n の列 (de Bruijn 列) になる。

## 使い方

`s` は `string` や `vector<int>` など、`size()` と `[]` があり、要素を `<` と `==` で比べられるもの。位置は 0-indexed。

- `lyndon_factorization(s)`: 分解の区切り `{0, ..., N}`。i 番目の因子は `s[res[i]:res[i+1]]`。空なら `{0}`。O(N)
- `min_cyclic_shift(s)`: `s[i:] + s[:i]` が辞書順最小になる i。複数あれば最小のもの。空なら 0。O(N)。実際の列は `rotate(s.begin(), s.begin() + i, s.end())` で作れる
- `min_suffix_of_prefixes(s)`: 長さ N の列。`res[i]` は `s[:i+1]` の空でない接尾辞のうち、辞書順最小のものの開始位置。O(N)
- `enumerate_lyndon_words(k, n, f)`: 文字 0, ..., k-1 の長さ 1 以上 n 以下の Lyndon 語を、辞書順に `f(const vector<int>& w)` に渡す
- `de_bruijn_sequence(k, n)`: 文字 0, ..., k-1、長さ n の de Bruijn 列のうち辞書順最小のもの。長さ k^n。k = 0 か n = 0 なら空

## 注意

- 最小周期 (巡回させて自分に一致する最小の回数) は、最小の巡回シフトに `lyndon_factorization` を使った最初の因子の長さ `res[1]`。
- de Bruijn 列は巡回的に読むもの。巡回させずに全ての列を含めたいときは、末尾に先頭の n - 1 文字をつなげる (長さ k^n + n - 1。n - 1 が k^n より大きければ繰り返してつなげる)。
- `enumerate_lyndon_words` の `w` は使い回すので、取っておくときはコピーする。`f` の中で書き換えない。個数はおよそ k^n / n (長さ n のものだけで) になる。
- 手元で N = 10^6 (全部同じ文字、ランダム、Fibonacci 文字列など) のとき、分解、巡回シフト、接尾辞のどれも 0.01 秒以下。`de_bruijn_sequence` は (k, n) = (2, 20), (10, 6) で 0.01 秒以下。

## テスト

[`test/lyndon-factorization/`](../../test/lyndon-factorization/) にジェネレータ・解答・愚直解がある。愚直解は、各因子が Lyndon 語で広義単調減少になる区切りの全探索 (1 通りであることも確かめる)、巡回シフトと接尾辞の総当たり、全ての列から Lyndon 語を定義どおりに選ぶ列挙、de Bruijn 列の辞書順の探索 (k^n <= 32 のとき)。解答側では、`string` と `vector` で同じ結果になるかと、de Bruijn 列に全ての長さ n の列が巡回的に 1 回ずつ現れるかを確かめる。空の列、長さ 1、全部同じ文字、短い列の繰り返し、Fibonacci 文字列、k や n が 0 や 1 の場合を含む。
