# 最長共通部分列 (LCS) と編集距離

コード: [`String/lcs.hpp`](../../String/lcs.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [EDPC F - LCS](https://atcoder.jp/contests/dp/tasks/dp_f) (`lcs(s, t)` をそのまま出す)
- [ ] [ABC185 E - Sequence Matching](https://atcoder.jp/contests/abc185/tasks/abc185_e) (答えは `edit_distance(A, B)`。`vector<int>` のまま渡す)

## 説明

2 つの列 a, b (`string` や `vector<int>`, `vector<ll>` など) について、最長共通部分列の長さと列そのもの、挿入・削除・置換がどれもコスト 1 の編集距離 (Levenshtein 距離) を求める。

- LCS は dp[i][j] = LCS(a[0..i), b[0..j)) の列方向の差 dp[i+1][j] - dp[i][j] (0 か 1) をビット列で持ち、b を 1 文字読むごとに 64 ビットの語の引き算 (Allison-Dix / Crochemore らの方法) で 1 行進める。O(NM / 64)。
- 値は座標圧縮するので、値の種類が多くても (10^9 程度の値でも) 動く。「b[j] と等しい a の位置」のビット列は、多く出る値 (|a| / 64 回以上) だけ先に作り、少ない値はその都度立てて消す。メモリは O(N + M)。
- `lcs` の復元は、ビット並列 DP の各行のビット列を全部持って (N M ビット = N M / 8 バイト) 後ろからたどる方式を選んだ。Hirschberg (メモリ O(N + M)) ではない。時間は O(NM / 64)。
- 編集距離は 1 行ずつの O(NM) の DP と、Myers のビット並列 O(NM / 64) の 2 つ。

## 使い方

- `lcs_length(a, b)`: LCS の長さ。O(NM / 64)、メモリ O(N + M)
- `lcs(a, b)`: LCS の 1 つ (a と同じ型)。O(NM / 64)、メモリ N M / 8 バイト
- `edit_distance(a, b)`: 編集距離。1 行ずつの DP で O(NM)、メモリ O(M)。コストを変えたいときはこれを書き換える
- `edit_distance_myers(a, b)`: 編集距離。Myers のビット並列で O(NM / 64)、メモリ O(N + M)
- a, b は同じ型で、`value_type` が `<` と `==` で比べられること。空の列もよい

## 注意

- 中では長い方をビットの向きにする (時間・メモリとも有利)。
- `lcs` のメモリは N = M = 10^4 で約 12.5 MB、3 × 10^4 で約 112 MB、5 × 10^4 で約 312 MB。
- 手元 (-O2) で N = M = 5 × 10^4 の `lcs_length` が 0.03〜0.06 秒 (値の種類 2、26、70、1000、10^9 のランダム)。N = M = 10^4 で `lcs` 0.005 秒、`edit_distance` 0.19 秒、`edit_distance_myers` 0.003 秒。N = M = 3000 で `edit_distance` 0.017 秒。
- 区間ごとの LCS を答えるクエリ問題 (Library Checker の Prefix-Substring LCS など) には使えない。

## テスト

[`test/lcs/`](../../test/lcs/) にジェネレータ・解答・愚直解がある。愚直解は表をまるごと持つ素朴な O(NM) の DP で、LCS の長さと編集距離を出す。解答側では `lcs` の結果が a と b の両方の部分列で長さが `lcs_length` と等しいこと、`edit_distance_myers` が `edit_distance` と等しいこと、`vector<int>`、`vector<ll>`、`string` (値が 26 未満のとき) で同じ結果になることを確かめる。値の種類は 2、26、10^9 以下の乱数 K 個 (K = 2, 5, 50, 1000)、少数の頻出値と 10^9 以下の乱数を混ぜたもの (先に作るビット列とその都度作るビット列の両方を通る)。長さ 0、1、64 の倍数 ±1、700 までを含み、b は独立に作る・a と同じ・a を少し変えたもの。
