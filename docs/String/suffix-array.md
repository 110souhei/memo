# 接尾辞配列 (Suffix Array) と LCP 配列

コード: [`String/suffix-array.hpp`](../../String/suffix-array.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Suffix Array](https://judge.yosupo.jp/problem/suffixarray)
- [ ] [Library Checker: Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) (N(N+1)/2 - LCP の和)
- [ ] [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e)

## 説明

列のすべての接尾辞を辞書順に並べた開始位置の列 (接尾辞配列) と、辞書順で隣り合う接尾辞の最長共通接頭辞の長さ (LCP 配列) を求める。

## 使い方

- `suffix_array(s)`: `string` や `vector<int>` などの接尾辞配列 (長さ N)。sa[i] は辞書順で i 番目の接尾辞の開始位置。O(N log N)
- `lcp_array(s, sa)`: 長さ N - 1 の LCP 配列。lcp[i] は s[sa[i]:] と s[sa[i+1]:] の最長共通接頭辞の長さ。O(N)

## 注意

- 要素は long long に変換して比べる。
- 任意の 2 つの接尾辞の LCP は、LCP 配列の区間最小 (`DataStructure/sparse-table.hpp` など) で求まる。
- 手元で N = 5 * 10^5 が 0.06 秒くらい。

## テスト

[`test/suffix-array/`](../../test/suffix-array/) にジェネレータ・解答・愚直解がある。愚直解は接尾辞を文字列のまま並べ、異なる部分文字列を set で数える。空文字列を含む。
