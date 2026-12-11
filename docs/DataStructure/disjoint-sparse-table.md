# Disjoint Sparse Table

コード: [`DataStructure/disjoint-sparse-table.hpp`](../../DataStructure/disjoint-sparse-table.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Static Range Sum](https://judge.yosupo.jp/problem/static_range_sum) (f を和にする)
- [ ] [Library Checker: Static RMQ](https://judge.yosupo.jp/problem/staticrmq) (f を min にする)

## 説明

更新のない列で、結合的な演算の区間の値を O(1) で求める。前計算は O(N log N)。

演算は結合的 (f(f(x, y), z) = f(x, f(y, z))) であればよい。単位元・逆元はいらず、冪等でも可換でもなくてよい。和、積、min、一次関数の合成、行列積などに使える。Sparse Table と違って和や合成にも使え、セグメント木と違ってクエリが O(1)。

## 使い方

- `DisjointSparseTable dst(v, f)`: `vector<T> v` と二項演算 f (ラムダでよい) から作る。O(N log N)
- `dst.query(l, r)`: 半開区間 [l, r) を左から順に結合した値 f(...f(f(v[l], v[l+1]), v[l+2])..., v[r-1])。l < r であること。O(1) (f を高々 1 回呼ぶ)

```cpp
DisjointSparseTable dst(a, [](ll x, ll y) { return x + y; });
ll s = dst.query(l, r);
```

## 注意

- 空区間 (l == r) は渡さない (単位元を持たないため)。
- f(x, y) の x が左側の区間の値。可換でない演算ではこの向きに書く。
- メモリは max(1, ceil(log2 N)) 段 × N 個の T (N = 5 × 10^5 の ll で約 76 MB)。
- 手元 (-O2) で N = Q = 5 × 10^5 のとき、和で前計算 0.025 秒・クエリ込み 0.03 秒、一次関数の合成 mod 998244353 で前計算 0.06 秒・クエリ込み 0.07 秒 (入出力を除く)。

## テスト

[`test/disjoint-sparse-table/`](../../test/disjoint-sparse-table/) にジェネレータ・解答・愚直解がある。一次関数の合成 mod 998244353 (可換でない)、和、min を、区間を左から順に結合した結果と比べる。N = 1、N が 2 冪と 2 冪 + 1、同じ値ばかりの列、l + 1 = r と全体 [0, N) のクエリを含む。
