# 連 (run) の列挙

コード: [`String/run-enumerate.hpp`](../../String/run-enumerate.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Run Enumerate](https://judge.yosupo.jp/problem/runenumerate) (返り値の個数と中身をそのまま出力する)
- [ ] [ARC060 F - Best Representation](https://atcoder.jp/contests/arc060/tasks/arc060_d) (接頭辞 S[0, i) が「良い文字列」でないのは、l = 0 の連で i が p の倍数かつ 2p <= i <= r となるものがあるとき。接尾辞も r = N の連で同様に分かる)

## 説明

文字列 S の連をすべて求める。連とは (p, l, r) の組で、次を満たすもの。

- S[l, r) の最小周期が p で、長さが 2p 以上ある
- 周期 p のまま左にも右にも伸ばせない

例えば `aabaab` の連は (1, 0, 2), (1, 3, 5), (3, 0, 6) の 3 つ。

連の個数は N 未満、(r - l) / p の合計は 3N 未満であることが知られている。文字列の中の繰り返しをまとめて扱う問題で使う。計算量は O(N log N) (分割統治 + Z algorithm)。

### 同じ文字列を 2 回つなげた部分文字列 (tandem repeat)

S[i, i + 2h) が同じ長さ h の文字列を 2 回つなげたものであることと、ある連 (p, l, r) について次が成り立つことは同値で、そのような連はちょうど 1 つに決まる。

- h は p の倍数で、l <= i かつ i + 2h <= r

よって、連 (p, l, r) と h = p, 2p, 3p, ... (2h <= r - l) の組ごとに、「開始位置 i が区間 [l, r - 2h] を動く」とまとめて扱える。組の個数は全体で O(N)。

- tandem repeat の個数 (開始位置と長さの組): 各組の r - l - 2h + 1 の合計
- 各 i から始まる (各 i を含む) ものの個数: 各組の区間を imos 法で足す

## 使い方

- `run_enumerate(s)`: `string` や `vector<int>` などを受け取り、連を {p, l, r} の形で並べた `vector<array<int, 3>>` を返す。0-indexed の半開区間 [l, r)。(p, l, r) の辞書順 (Library Checker と同じ)。O(N log N)

```cpp
for (auto [p, l, r] : run_enumerate(s)) {
    // S[l, r) の最小周期が p
}
```

## 注意

- 空の列には空を返す。
- 要素は `==` で比べるだけなので、値の範囲に制限はない。
- 1 つの [l, r) に対する連は 1 つだけで、最小でない周期 (2p, 3p, ...) は返さない。
- Z algorithm は関数の中に持つので、`String/z-algorithm.hpp` と一緒に貼っても名前はぶつからない。
- 手元で N = 2 × 10^5 のとき、全部同じ文字で 0.03 秒、フィボナッチ文字列で 0.05 秒、2 種類の文字のランダムで 0.07 秒。N = 10^6 でも 0.5 秒以内。

## テスト

[`test/run-enumerate/`](../../test/run-enumerate/) にジェネレータ・解答・愚直解がある。愚直解は (p, l, r) をすべて定義どおりに調べ、tandem repeat の個数も部分文字列の比較で数える。空文字列、N = 1、同じ文字だけ、文字の種類が 1〜3 のランダム、フィボナッチ文字列、周期的な文字列 (数文字の書き換えや連結を含む) を入れている。`vector<int>` と `vector<ll>` (負の値や大きい値) で同じ結果になるかも確かめる。
