# ガウスの消去法 (行列式・ランク・逆行列・連立一次方程式)

コード: [`Math/gaussian-elimination.hpp`](../../Math/gaussian-elimination.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) (`determinant`)
- [ ] [Library Checker - Rank of Matrix](https://judge.yosupo.jp/problem/matrix_rank) (`matrix_rank`)
- [ ] [Library Checker - Inverse Matrix](https://judge.yosupo.jp/problem/inverse_matrix) (`matrix_inverse`)
- [ ] [Library Checker - System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) (`linear_equation`)
- [ ] [ABC253 Ex - We Love Forest](https://atcoder.jp/contests/abc253/tasks/abc253_h) (行列木定理で頂点集合ごとの全域木の個数を `determinant`)

## 説明

行の入れ替え・定数倍・他の行への足し込みで行列を掃き出す。体 (modint や `double`) の上で、行列式・ランク・逆行列・連立一次方程式の解と解空間の基底を O(N^3) で求める。

## 使い方

成分の型 `T` は `T(0)`, `T(1)`, `+ - * /`, `-=`, `*=`, 単項 `-`, `==` が使えること。行列は `vector<vector<T>>`。

- `gaussian_elimination(a, w = -1)`: a をその場で行簡約階段形にし、ピボットの列番号の列を返す (長さがランク)。掃き出すのは先頭 w 列 (負なら全列)。O(H W min(H, w))
- `matrix_rank(a)`: ランク
- `determinant(a)`: 正方行列 a の行列式。O(N^3)
- `matrix_inverse(a)`: 逆行列。正則でなければ空。O(N^3)
- `linear_equation(A, b)`: A x = b (A は H × W)。解がなければ空。あれば先頭が解の 1 つ、残りが A v = 0 の解空間の基底 (W - ランク 本)。O(H W min(H, W))

## 注意

- `double` などの浮動小数点のときは絶対値最大の行をピボットにし、絶対値が `1e-9` 未満を 0 とみなす。それ以外の型は 0 でない最初の行をピボットにする。
- mod が素数でない (割り算できない) ときは使えない。
- 500 × 500 (mod 998244353) で行列式 0.06 秒、逆行列 0.25 秒 (手元)。
- `xor` の連立方程式 (F_2) は `bitset` で書いたほうが 64 倍ほど速い。

## テスト

[`test/gaussian-elimination/`](../../test/gaussian-elimination/) にジェネレータ・解答・愚直解がある。mod 3 と mod 5 の小さい行列で比べる。愚直解は、行列式を置換の総和で、ランクと解けるかを全ての x についての A x の列挙で求める。解答側では、逆行列・解・基底を A に掛けて確かめ、`double` 版の行列式を整数の行列式と比べる。
