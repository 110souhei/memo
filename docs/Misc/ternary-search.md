# 凸関数の最小化 (二分探索・黄金分割探索)

コード: [`Misc/ternary-search.hpp`](../../Misc/ternary-search.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

整数区間での凸関数の最小点を高速に求める `convex_argmin` と、実数区間でユニモーダル関数の最小点を二分を利用した `golden_section_min` を提供する。  
凸関数は `f(x+1)-f(x)` が非減少であることを前提とし、計算量は `O(log(hi-lo))` である。  
ユニモーダル関数は単調増減のみに依存し、反復回数 `iter` で精度を決める。  
両者とも `functor` を受け取るので、ラムダ式で簡潔に定義できる。

## 使い方

- `convex_argmin(long long lo, long long hi, F f)`:  
  整数区間 `[lo, hi]` で凸関数 `f` の最小値を持つ最小の整数 `x` を返す。  
  O(`log(hi - lo)`) 評価。  
- `golden_section_min(double lo, double hi, F f, int iter = 100)`:  
  開区間 `(lo, hi)` 上のユニモーダル関数 `f` の最小点を返す。  
  `iter` で行う反復回数を指定可能。O(`iter`) 評価。  

## 注意

- `convex_argmin` は `f` が整数 `x` に対して有界で convex であることを仮定。  
- `golden_section_min` は関数がユニモーダル（左側単調増加、右側単調減少）であることを要する。  
- 実装はヘッダ内に定義されているため、コンパイル時にインライン化される。  
- 速度は未計測。  

## テスト

[`test/ternary-search/`](../../test/ternary-search/) にジェネレータ・解答・愚直解がある。<愚直解は何をしているか>。<gen が含む端のケース>。
