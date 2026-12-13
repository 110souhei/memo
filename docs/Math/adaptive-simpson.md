# 適応シンプソン法と Gauss-Legendre 求積

コード: [`Math/adaptive-simpson.hpp`](../../Math/adaptive-simpson.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

数値積分の関数を提供する。  
`integrate` は adaptive Simpson を Richardson 補正付きで実装。  
`gauss_legendre` は 5点 Gauss‑Legendre の複合積分を実装。  
計算量は `integrate` で深さ 50 の再帰、`gauss_legendre` は `pieces` 回の点評価。  
オーダーは実装上は `O(pieces)`。

## 使い方

- `integrate(f, a, b, eps = 1e-10)`: 
  半開区間 `[a, b)` で実数 `f` を積分。`eps` 以上の精度が保証される。O(1)  
- `gauss_legendre(f, a, b, pieces)`: 
  5点 Gauss‑Legendre を複合して積分。`pieces` は分割数。`a` と `b` は 0-indexed ではなく実数。O(pieces)  

## 注意

- `a` と `b` が等しければ結果は 0。  
- 区間を逆順に指定した場合は符号を反転して計算。  
- 途中で深さ 50 を超えると最深レベルでの結果を返す。  
- 速度は測定していない。

## テスト

[`test/adaptive-simpson/`](../../test/adaptive-simpson/) にケース生成、正解、愚直解がある。愚直解は多項式の場合は解析積分、正弦・余弦・指数・分式はそれぞれの反微分から直接計算している。生成器は [-3, 3] の範囲で 1 桁の小数の端点を含むテストケースを作成する。  
---
