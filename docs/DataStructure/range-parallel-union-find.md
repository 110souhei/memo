# 区間を並列に併合する Union-Find (Range Parallel Union-Find)

コード: [`DataStructure/range-parallel-union-find.hpp`](../../DataStructure/range-parallel-union-find.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) (そのまま。コールバックで成分ごとの和と答えを更新する)
- [ ] [Yahoo プロコン 2018 決勝 D - LCP(prefix,suffix)](https://atcoder.jp/contests/yahoo-procon2018-final/tasks/yahoo_procon2018_final_d) (`unite(0, N-i, l_i)` で等しい文字を全部まとめてから、`l_i` の次の文字どうしが別の成分かを `same` で見る)
- [ ] [ABC349 G - Palindrome Construction](https://atcoder.jp/contests/abc349/tasks/abc349_g) (下の「回文」のやり方で等しい文字をまとめ、前から貪欲に決める)

## 説明

「i = 0, ..., k-1 のすべてについて a+i と b+i を併合する」という操作を、オンラインで速く処理する Union-Find。「部分文字列 S[a, a+k) と S[b, b+k) が等しい」という条件から、等しい文字をまとめる問題などで使う。

長さ 2^l の区間を 1 頂点とみた Union-Find を、段 l ごとに持つ。長さ k の操作は、長さ 2^l の区間 2 つ (重なってよい) の併合に直す。段 l で実際に併合が起きたときだけ、区間を半分に分けて段 l-1 へ伝える。すでに同じ成分なら、下の段も併合が済んでいるので何もしなくてよい。

併合は各段で高々 N-1 回しか起きないので、全体で O(N log N α(N) + Q α(N))。メモリは int で約 N log N 個。

## 使い方

- `RangeParallelUnionFind uf(n)`: 頂点は 0-indexed。O(N log N)
- `uf.unite(a, b, k)`: i = 0, ..., k-1 について a+i と b+i を併合し、実際に併合が起きた回数 (減った成分の数) を返す。`0 <= a, b` かつ `a + k <= n`, `b + k <= n` が前提。区間が重なっていても、`a = b` や `k = 0` でもよい。`k` を省くと 1
- `uf.unite(a, b, k, f)`: 頂点の併合が起きるたびに `f(x, y)` を呼ぶ。`x` は併合後の代表、`y` は併合で代表でなくなった頂点 (どちらも併合前の代表)。呼ばれる時点で併合は済んでいて、`uf.size(x)` は併合後のサイズ
- `uf.leader(x)`, `uf.same(a, b)`, `uf.size(x)`: 償却 O(α(N))
- `uf.count()`: 連結成分の数

成分ごとの和 `sum` と、同じ成分の 2 頂点の積の総和 `ans` を管理する例:

```cpp
RangeParallelUnionFind uf(n);
uf.unite(a, b, k, [&](int x, int y) {
    ans = (ans + sum[x] * sum[y]) % mod;
    sum[x] = (sum[x] + sum[y]) % mod;
});
```

回文の条件 (S と、S を逆向きにした列の区間が等しい) は、頂点を 2N 個にして、`2N-1-i` を「逆向きの列での i」とみる。はじめに全部の i で `unite(i, 2N-1-i)` としておけば、中心 i、半径 r (S[i-r..i+r] が回文) の条件は `unite(i, 2N-1-i, r+1)` になる。

## 注意

- コールバック `f` の中で、同じ `uf` の `unite` を呼ばないこと。`leader`, `same`, `size` は呼んでよい。
- N = 5 × 10^5 で約 34 MB 使う。
- 手元で N = Q = 5 × 10^5 のとき、コールバックで上の例の値を管理して最大約 0.28 秒 (入出力を除く。ランダム、短い区間だけ、長い区間だけ、周期的なものなど 8 種類)。

## テスト

[`test/range-parallel-union-find/`](../../test/range-parallel-union-find/) にジェネレータ・解答・愚直解がある。愚直解は頂点の組を 1 つずつ併合し、積の総和を定義どおり全部の組から求める。操作ごとに積の総和・併合の回数・成分の数を、最後に成分の分かれ方・サイズ・和を比べる。N = 0, 1、k = 0、k = N、a = b、重なる区間、2 のべき乗の前後の長さ、値がすべて 0 や mod-1 のケースを含む。
