# ModInt (法をコンパイル時に決める modint)

コード: [`Math/modint.hpp`](../../Math/modint.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice K - Range Affine Range Sum](https://atcoder.jp/contests/practice2/tasks/practice2_k)
- [ ] [Library Checker - Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) (ページが JavaScript 描画のため、実在は GitHub の library-checker-problems で確認)
- [ ] [Library Checker - Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) (同上)
- [ ] [ABC357 D - 88888888](https://atcoder.jp/contests/abc357/tasks/abc357_d)
- [ ] [ABC156 D - Bouquet](https://atcoder.jp/contests/abc156/tasks/abc156_d)
- [ ] [AOJ NTL_1_B - べき乗](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=NTL_1_B)

## 説明

値をつねに [0, MOD) に保ち、四則演算・累乗・逆元を mod MOD で計算する。

- `==` と `!=` があるので、遅延セグ木 (`lazy-segtree.cpp`) の要素や作用素 (`pair<mint, mint>` のアフィン変換など) にそのまま乗せられる (issue #10)。
- 法はテンプレート引数で 1 <= MOD < 2^31。別名 `mint = ModInt<998244353>` を用意している。10^9+7 のときは `using mint = ModInt<1000000007>;` に書き換える (または別名を足す)。
- `template/t.cpp` のグローバル変数 `mod` とは無関係 (名前もぶつからない)。

## 使い方

コンストラクタ:

- `ModInt()`: 0
- `ModInt(v)`: 整数 v (int, long long, unsigned long long, __int128 など。負でもよい) を mod MOD した値。暗黙に変換されるので `mint x = -1; x + 1; 2 * x; x == 0` などと書ける。

メソッド・演算子:

- `val()`: [0, MOD) の値を int で返す。O(1)
- `+`, `-`, `*` と `+=`, `-=`, `*=`: mod MOD での演算。O(1)
- `/`, `/=`: 逆元を掛ける。O(log MOD)
- 単項 `-`, 単項 `+`。O(1)
- `==`, `!=`: 値 (mod MOD) が等しいか。整数とも比べられる (`x == 0` など)。O(1)
- `pow(n)`: x^n。n は long long。n < 0 のときは `inv()` の -n 乗。O(log |n|)
- `inv()`: 逆元 x^{-1}。O(log MOD)
- `get_mod()`: 法 MOD を返す (static)。
- `cin >> x`: 整数を 1 つ (long long の範囲、負でもよい) 読んで mod を取る。
- `cout << x`: `val()` を出力する。

遅延セグ木での使い方の例 (区間アフィン変換・区間和): 要素は `pair<mint, mint>` (和, 長さ)、作用素は `pair<mint, mint>` (x → bx + c)、単位元はそれぞれ `{0, 0}` と `{1, 0}`。実際のコードは [`test/modint/sol.cpp`](../../test/modint/sol.cpp) にある。

## 注意

- 割り算 (`/`, `/=`, `inv()`, 負の指数の `pow`) は、法が素数で、割る数が 0 でないこと。逆元は拡張ユークリッドで求めるので、法と互いに素なら法が素数でなくても正しい。
- 逆元がないとき (0 で割るなど) の結果は意味のない値になる (エラーにはならない)。
- `<` はないので、map のキーにしたりソートしたりはできない。
- テンプレート引数の名前が `MOD` なので、利用側で `#define MOD ...` すると壊れる。
- `cpp.json` には古い `class mint` のスニペットがあり、同時に貼ると名前がぶつかる。

## テスト

[`test/modint/`](../../test/modint/) にジェネレータ・解答・愚直解がある。`lazy-segtree.cpp` に乗せたときの確認も含む。
