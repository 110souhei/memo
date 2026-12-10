# ローリングハッシュ

コード: [`String/rolling-hash.hpp`](../../String/rolling-hash.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e) (長さで二分探索)
- [ ] [ABC284 F - ABCBAC](https://atcoder.jp/contests/abc284/tasks/abc284_f)
- [ ] [Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) (`lcp` で各位置を O(log N))

## 説明

列の部分列のハッシュを O(1) で求め、部分列どうしが等しいかを確率的に判定する。法は 2^61 - 1、基数は実行ごとにランダム。

## 使い方

- `RollingHash rh(s)`: `string` や `vector<int>` から作る。O(N)
- `rh.get(l, r)`: 半開区間 [l, r) のハッシュ (`unsigned long long`)。長さが同じ区間どうしなら、ハッシュが等しい ⇔ (ほぼ確実に) 列が等しい。O(1)
- `rh.lcp(b, l1, r1, l2, r2)`: rh の [l1, r1) と b の [l2, r2) の最長共通接頭辞の長さ。b は rh 自身でもよい。O(log N)
- `RollingHash::concat(h1, h2, len2)`: 列 A (ハッシュ h1) の後ろに列 B (ハッシュ h2、長さ len2) をつなげた列のハッシュ。O(1)

## 注意

- 長さの違う区間のハッシュを比べない (要素に 0 があると、長さが違っても同じハッシュになることがある)。
- 異なるオブジェクトどうしでも基数は共通なので比べてよい。
- 要素は `unsigned long long` に変換して使う。負の値もそのまま使えるが、異なる値が 2^61 - 1 を法として等しくならないこと。

## テスト

[`test/rolling-hash/`](../../test/rolling-hash/) にジェネレータ・解答・愚直解がある。2 つの文字列の区間が等しいか、lcp、concat を直接比べた結果と照らし合わせる。
