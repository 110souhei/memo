title: 最長共通部分列 (LCS)
lead: 2 つの文字列の両方に、順番を保って現れる文字の並びのうち、最も長いものを表で求める。
source: String/lcs.hpp
complexity: O(|S| × |T|)

## 定義
文字列からいくつかの文字を (0 個でもよい) 取り除き、残りを順番を変えずに並べたものを部分列という。S と T の両方の部分列になっている文字列のうち、最も長いものを最長共通部分列 (LCS) と呼ぶ。

S の先頭 i 文字と T の先頭 j 文字の LCS の長さを dp[i][j] とする。最後の文字が同じならそれを使い、違えばどちらかの最後の文字を捨てる。表を埋めたあと、右下から逆にたどると LCS そのものが求まる。

## 疑似コード
init|dp[0][j] ← 0, dp[i][0] ← 0
same|i = 1..|S|, j = 1..|T| の順に:
same|    S[i] = T[j] なら: dp[i][j] ← dp[i-1][j-1] + 1
diff|    違えば: dp[i][j] ← max(dp[i-1][j], dp[i][j-1])
|
trace|(i, j) ← (|S|, |T|) から、i か j が 0 になるまで:
take|    S[i] = T[j] なら: その文字を答えの先頭に加え、左上へ
up|    dp[i-1][j] ≧ dp[i][j-1] なら: 上へ
left|    そうでなければ: 左へ

## 用語
dp[i][j]: S の先頭 i 文字と T の先頭 j 文字の LCS の長さ。
復元: dp の値がどこから来たかを逆にたどること。左上へ進んだときの文字が LCS に入る。

## 凡例
cell cur: いま計算しているマス
cell range: 値のもとになるマス
cell done: 復元で通ったマス

## 問題
- [EDPC F - LCS](https://atcoder.jp/contests/dp/tasks/dp_f) 復元まで必要
- [AOJ ALDS1_10_C - Longest Common Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C) 長さだけ
- [ABC185 E - Sequence Matching](https://atcoder.jp/contests/abc185/tasks/abc185_e) 同じ形の DP (編集距離)

## 実装
Input: parseWords min 2, max 2, maxLen 12 -> { s, t }. inputHelp: 1 行目に S、2 行目に T を半角の英数字で書く (12 文字まで)。
Presets: 基本の例 (axyb / abyxb); EDPC の入力例 2 (aa / xayaz); 長めの例 (agcat / gactac); 共通の文字がない (abc / xyz).
Random: two words of length 5..7 with letters 'abcd'.
Views: table 'dp' with head ['', ...letters of T], rows for i = 0..|S| with name = '' for i = 0, else the letter S[i]; (|T| + 1 cells per row, null before they are computed); states: cur on (i, j), range on the cells used, in the traceback done (group 0) on all cells visited so far; list 'LCS' with the letters found so far (state done).
Steps: first at [], `S = ..., T = ...。dp の表を上の行から順に埋める。` with an empty table; at [init] `どちらかが空なら、共通部分列の長さは 0。`; one step per cell at [same] `S[i] = T[j] = c が同じなので、左上の x に 1 を足して y。` (range on the upper left cell) or at [diff] `S[i] = a と T[j] = b が違うので、上の x と左の y の大きい方で z。` (range on both); positions in messages are 1-based; start of the traceback at [trace] `表が埋まった。LCS の長さは L。右下から逆にたどる。`; then at [take] `S[i] = T[j] = c なので LCS に入れて、左上へ。`, at [up] `文字が違い、上の値が左以上なので、上へ。`, at [left] `文字が違い、左の値の方が大きいので、左へ。`; last at [] `端に着いたので終わり。LCS は「...」で、長さは L。` (or `共通部分列は空。長さは 0。`)
Result: the LCS string.

## 愚直解
input: { s, t }. Result: the string found by this procedure: let f(i, j) be the LCS length of the first i letters of s and the first j letters of t (memoized recursion). Start at i = |s|, j = |t|; while i > 0 and j > 0: if s[i-1] == t[j-1] put this letter in front of the answer and decrease both; else if f(i-1, j) >= f(i, j-1) decrease i; else decrease j.
