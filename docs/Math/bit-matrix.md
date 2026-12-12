# F_2 (mod 2) の行列

コード: [`Math/bit-matrix.hpp`](../../Math/bit-matrix.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Matrix Product (Mod 2)](https://judge.yosupo.jp/problem/matrix_product_mod_2) (`A * B`)
- [ ] [Library Checker - Rank of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_rank_mod_2) (`rank`)
- [ ] [Library Checker - Determinant of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_det_mod_2) (`determinant`)
- [ ] [Library Checker - Inverse Matrix (Mod 2)](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) (`inverse`)
- [ ] [Library Checker - System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) (`linear_equation`)
- [ ] [典型90 057 - Flip Flap](https://atcoder.jp/contests/typical90/tasks/typical90_be) (スイッチを変数にして `linear_equation`。答えは 2^(基底の本数))
- [ ] [ABC366 G - XOR Neighbors](https://atcoder.jp/contests/abc366/tasks/abc366_g) (隣接行列と b = 0 で `linear_equation`。k 本目の基底を各頂点の k ビット目にする)
- [ ] [ABC276 Ex - Construct a Matrix](https://atcoder.jp/contests/abc276/tasks/abc276_h) (1 と 2 を 0 と 1 に対応させ、二次元累積 XOR を変数にして `linear_equation`)

## 説明

成分が 0 と 1 で、足し算が XOR、掛け算が AND の行列。1 行を 64 ビットの語の列で持ち、64 列をまとめて処理する。大きさは実行時に決まる。スイッチとランプのような XOR の連立方程式や、mod 2 の数え上げ (偶奇) に使う。

積は、右の行列の 8 行ずつについて 256 通りの和の表を作って引く (Method of Four Russians)。ランク・行列式・逆行列・連立一次方程式は、行どうしの XOR を語単位で行うガウスの消去法。

## 使い方

添字は 0-indexed。`A` は H × W とする。

- `BitMatrix A(h, w)`: 全部 0 の h × w 行列。`BitMatrix::identity(n)` は単位行列
- `A.height()`, `A.width()`, `A.empty()`: 行数、列数、行数が 0 か
- `A.get(i, j)`, `A.set(i, j, x)`, `A.flip(i, j)`: 要素の取得・代入・反転。O(1)
- `A.set_row(i, s)`, `A.get_row(i)`: 行 i を長さ W の 01 文字列で設定・取得。O(W)
- `A + B`, `A * B`, `+=`, `*=`, `==`, `!=`: 和 (XOR) は O(HW/64)。H × K と K × W の積は O(K(H + 256)W / (8・64))、H < 64 のときは表を使わず O(HKW/64)
- `A * v`: 列ベクトル (`vector<int>`、値は 0 か 1) との積を `vector<int>` で返す。O(HW/64)
- `A.pow(e)`: 正方行列の e 乗 (e >= 0)。積を O(log e) 回
- `A.rank()`: ランク。O(HW (1 + min(H, W) / 64))
- `A.determinant()`: 正方行列の行列式 (0 か 1)。O(N^3 / 64)
- `A.inverse()`: 逆行列。正則でなければ空 (`empty()`)。O(N^3 / 64)
- `A.linear_equation(b)`: A x = b (b は長さ H の `vector<int>`)。解がなければ空。あれば、行 0 が解の 1 つ、行 1 以降が A v = 0 の解空間の基底 (W - ランク 本) になった行列を返す。O(HW (1 + min(H, W) / 64))
- `A.sweep(c_end, full)`: 先頭 c_end 列をその場で掃き出し、ピボットの列番号の列を返す。`full` なら行簡約階段形、そうでなければ階段形

```cpp
BitMatrix res = A.linear_equation(b);
if (res.empty()) {
    // 解なし
} else {
    int dim = res.height() - 1;  // 解は 2^dim 個
    string x = res.get_row(0);   // 解の 1 つ
}
```

## 注意

- 大きさの合わない積や和、範囲外の添字は調べない。
- `row(i)` で語を直接書き換えるときは、列 W 以降の余ったビットを 0 のままにする (積・比較がこれを前提にしている)。
- 0 × 0 の行列の逆行列は空なので、正則でないときと区別できない。
- AND と OR (到達可能性など) の行列積ではない。
- 手元で 4096 × 4096 のとき、積 0.06 秒、ランク・行列式 0.09 秒、逆行列 0.32 秒、連立一次方程式 0.15 秒。1000 × 1000 の 10^18 乗は 0.08 秒。

## テスト

[`test/bit-matrix/`](../../test/bit-matrix/) にジェネレータ・解答・愚直解がある。6 × 6 以下では、愚直解はランクと解けるかを全ての x についての A x の列挙で、行列式を置換の総和で求める。大きさが 62〜66 や 127〜130 など 64 の倍数の前後のケースでは、`vector<vector<int>>` を 1 要素ずつ掃き出す。積と累乗はどちらも定義どおりに計算する。解答側では、逆行列・解・基底を A に掛けて確かめる。行数や列数が 0、全部 0、全部 1、ランクの低い行列、正則な行列、置換行列を含む。
