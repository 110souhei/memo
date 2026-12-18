title: 2 次元ローリングハッシュ (長方形のパターン検索)
lead: 各行で横に転がすハッシュを作り、その値を縦にもう一度転がしてまとめる。パターンと同じハッシュの位置が、パターンの現れる場所。
source: String/rolling-hash-2d.hpp
complexity: O(HW)

## 定義
H × W の文字の表の中で、R × C の表 (パターン) と一致する場所をすべて求める。全部の位置で文字を比べると O(HWRC)。

各行で、長さ C の区間のハッシュ h = Σ s[c + k] B1^(C−1−k) を、左から 1 文字ずつ転がして求める (先頭の文字の分を引き、B1 倍して次の文字を足す)。次に各列 c で、縦に R 個並んだ行ハッシュを、同じように基数 B2 で上から転がしてまとめる。こうして全位置の R × C の長方形のハッシュが O(HW) で求まり、パターンのハッシュと比べればよい。実際は大きな素数で割った余りを使うが、このページは表が小さいので、文字を a = 1, b = 2, c = 3、B1 = 4、B2 = 4^C として割らずに計算する (4 進数で書いた数そのものなので、衝突しない)。

## 疑似コード
rowhash|各行で、長さ C の区間のハッシュを左から転がして求める
pat|パターンも同じように、行ごとのハッシュを縦にまとめる
colhash|列 c ごとに、縦に R 個並んだ行ハッシュを上から転がしてまとめる
match|  パターンのハッシュと等しい位置を答えに加える
end|見つかった位置が答え

## 用語
ローリングハッシュ: 文字列を B 進数の数とみなした値。区間をずらすとき、出ていく文字の分を引いて B 倍し、入る文字を足せば O(1) で更新できる。

## 凡例
cell range: いま見ている列
cell done: パターンが現れた長方形
cell active: パターンと等しいハッシュ

## 問題
- [AOJ ALDS1_14_C - Pattern Search](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_C) このページと同じ問題

## 実装
Input text: the grid lines, a line "---", then the pattern lines; letters a, b, c only; the grid has 1..5 rows of the same length 1..8; the pattern 1..3 rows of the same length 1..4, not larger than the grid. Write the parser yourself with Viz.fail: 表とパターンを「---」の行で区切ってください / 文字は a、b、c にしてください / 表の行は同じ長さにしてください (5 行、8 文字まで) / パターンの行は同じ長さにしてください (3 行、4 文字まで) / パターンは表より小さくしてください. parse returns { grid: [strings], pat: [strings] }. inputHelp: 表を 1 行ずつ (5 行 8 文字まで)、「---」の行のあとにパターンを 1 行ずつ (3 行 4 文字まで)。文字は a、b、c。
Presets: 基本の例 (abcab / bcabc / abcab / cabca / --- / ab / bc); 重なる位置 (aaaa / aaaa / aaaa / --- / aa / aa); 見つからない (abc / bca / cab / --- / aa).
Random: a 4 × 6 grid of letters 'ab'; a 2 × 2 pattern copied from a random position of the grid with probability 1/2, otherwise random 'ab'.
Values: a = 1, b = 2, c = 3; B1 = 4; the row hash of length C at (r, c) = Σ_{k<C} val(grid[r][c + k]) × 4^(C−1−k); B2 = 4^C; the rectangle hash at (r, c) = Σ_{k<R} rowhash(r + k, c) × B2^(R−1−k). All values are exact integers (< 4^12).
Views: table '表' (head 0..W-1, rows named `${r}` with the letters; in a colhash step the cells of the columns c..c+C-1 'range'; the cells of every match found so far 'done'); table '行ハッシュ' (head c = 0..W-C, rows r = 0..H-1 named `${r}`; null until computed in its rowhash step; in a colhash step the column c 'range'); table '長方形のハッシュ' (head c = 0..W-C, rows r = 0..H-R named `${r}`; null until computed; cells equal to the pattern hash 'active'); list 'パターンのハッシュ' (one item, null until the pat step); list '見つかった位置' (items `(${r}, ${c})`).
Steps: per grid row at [rowhash] `${r} 行目: 長さ ${C} の区間のハッシュを左から転がす: ${values joined with ', '}。`; at [pat] `パターン: 行ごとのハッシュ ${values joined with ', '} を縦にまとめて ${P}。`; per column c at [colhash] `列 ${c}: 縦に ${R} 個まとめたハッシュを上から転がす: ${values joined with ', '}。` (at [colhash, match] with `${rows joined with ', '} 行目から始まる位置がパターンと一致。` appended when some match); last at [end] `パターンが現れる位置は ${k} か所。`
Result: the array of [r, c] of the matches in row-major order.

## 愚直解
input: { grid, pat }. For every top-left (r, c) with r + R <= H and c + C <= W compare all characters. Result: the matching [r, c] in row-major order.
