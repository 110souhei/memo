# Hessenberg 化と QR 法による固有値

コード: [`Math/hessenberg-qr-eigen.hpp`](../../Math/hessenberg-qr-eigen.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

実正方行列の固有値を計算する。ハウスホルダー変換で上ヘッセンベルグ形に変換し、Francis のダブルシフト QR 法で減次して求める。計算量は `O(n^3)`。戻り値は実部の昇順で、実部が等しい場合は虚部の昇順に並べた `std::vector<std::complex<double>>`。

## 使い方

- `vector<complex<double>> eigenvalues(vector<vector<double>> mat)`:  
  `mat` は `n × n` の実数行列。0-indexed。`n = 0` の場合は空ベクトルを返す。計算量は `O(n^3)`。

## 注意

- 入力行列は実数である必要がある。`vector<vector<double>>` の各成分は double である。
- 行列が正則でない場合でも計算は実行されるが、数値誤差により精度が低下する可能性がある。
- 速度は未計測。実行時間は行列サイズに比例して増大する。

## テスト

[`test/hessenberg-qr-eigen/`](../../test/hessenberg-qr-eigen/) にジェネレータ・解答・愚直解がある。  
愚直解は Faddeev–LeVerrier 法で特徴多項式を作り、Durand–Kerner 方法で根を求めている。  
`gen` が生成するテストケースは、n を 0〜6 の範囲でランダムに選び、要素を [-5, 5] の整数で構成する。特殊行列形状（対称、上三角、下三角、対角）も含む。`big` パラメータが指定されると、n = 300 の一つのテストケースが dense 行列で生成される。
