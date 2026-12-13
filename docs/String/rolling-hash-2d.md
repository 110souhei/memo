# 2 次元ローリングハッシュ (パターン照合)

コード: [`String/rolling-hash-2d.hpp`](../../String/rolling-hash-2d.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

2D パターン一致を高速に行う。grid と pat のそれぞれの行を1次元 rolling hash で表し、さらに列方向にもう一度 rolling hash を適用することで 2 次元ハッシュを得る。O(HW) で全位置を検査できる。計算量は入力サイズに比例し、定数は小さいため 1000 × 1000 grid と 100 × 100 pattern でも高速に動作する。

## 使い方

- `find_2d(const vector<string>& grid, const vector<string>& pat)`: 入力は 0-indexed で、行列は半開区間で扱う。grid が pat より小さい場合は空ベクタを返す。O(HW)  
- 内部で使用する `B1`, `B2` はランダムに生成され、すべての呼び出しで同じである。  
- 返却値は `(r, c)` のペアで、`r` が行、`c` が列。結果は昇順にソートされる。 O(W) でソートする。

## 注意

- grid と pat の行数・列数が 0 の場合は空行を含む pattern とみなす。  
- パターンが grid よりも広い・高い場合は空ベクタを返す。  
- 文字は `char` として 0 から 255 の範囲で扱う。  
- 速度: 手元で 1000 × 1000 grid, 100 × 100 pattern の最大ケース (`gen 1 big`) が 0.17 秒 (sol.cpp 全体)  

## テスト

[`test/rolling-hash-2d/`](../../test/rolling-hash-2d/) にジェネレータ・解答・愚直解がある。愚直解は grid と pat を全位置で cell by cell で比較して一致箇所を列挙している。`gen` は grid と pat が最大サイズで同じ文字で埋められ、位置が多いケースを含む。
