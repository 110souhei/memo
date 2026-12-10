# 行列

コード: [`Math/matrix.hpp`](../../Math/matrix.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [EDPC R - Walk](https://atcoder.jp/contests/dp/tasks/dp_r) (隣接行列の K 乗)
- [ ] [ABC293 E - Geometric Progression](https://atcoder.jp/contests/abc293/tasks/abc293_e) (2x2 行列の累乗。法 M が入力で決まるので要素型を工夫する)
- [ ] [ABC009 D - 漸化式](https://atcoder.jp/contests/abc009/tasks/abc009_4) (足し算を XOR、掛け算を AND にした型を自作して載せる)
- [ ] [Library Checker: Matrix Product](https://judge.yosupo.jp/problem/matrix_product)
- [ ] [Library Checker: Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix)

## 説明

要素の型をテンプレートにした行列。和・差・積・累乗と、行列とベクトルの積ができる。要素型は `ll` でも modint でもよい。

## 使い方

- `Matrix<T> A(h, w)`: h 行 w 列、全要素 `T()` で初期化。`Matrix<T> A(h, w, v)` なら全要素 v。
- `Matrix<T> A(vec)`: `vector<vector<T>>` から作る。
- `Matrix<T>::identity(n)`: n 次の単位行列。
- `A[i][j]`: 要素へのアクセス。`A.height()`, `A.width()` で大きさ。
- `A + B`, `A - B`, `A += B`, `A -= B`: 同じ大きさどうし。O(hw)
- `A * B`, `A *= B`: (h x m) と (m x w) の積。O(hmw)
- `A * v`: 行列と列ベクトル (`vector<T>`、長さ = A の列数) の積。O(hw)
- `A.pow(e)`: 正方行列の e 乗 (e >= 0)。0 乗は単位行列。O(n^3 log e)
- `A == B`, `A != B`

```cpp
// フィボナッチ数の第 n 項 (mod 998244353)
Matrix<mint> A({{1, 1}, {1, 0}});
mint f = A.pow(n)[0][1];
```

## 注意

- 大きさが合っているかはチェックしない。
- 要素型 T には `T()` が 0 (足し算の単位元)、`T(1)` が 1 (掛け算の単位元) になること、`+=`, `-=`, `*` があることを要求する。半環 (max-plus など) を載せるときは、この 2 つが単位元になるように型を作る。
- `ll` のままだと積や累乗ですぐオーバーフローする。mod を取るなら modint を使う。

## テスト

[`test/matrix/`](../../test/matrix/) にジェネレータ・解答・愚直解がある。要素型は `unsigned long long` (2^64 で割った余り) で、和・差・積・累乗・ベクトル積を素朴な三重ループと e 回の掛け算の結果と比べている。
