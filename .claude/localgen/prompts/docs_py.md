Write the Japanese documentation of the Python module `{{lib}}`. Use plain form (常体: 〜する、〜である) and short sentences. Do not invent features that the code does not have. No LaTeX: write formulas in backticks (`O(2^n)`, `|x>`). No trailing spaces at line ends.

Output Markdown with exactly this structure and nothing else:

# <日本語の名前。例: 「Grover のアルゴリズム」「量子フーリエ変換 (QFT)」>

## 説明

<何をするアルゴリズムか、回路の組み立て方の要点、使う量子ビット数とゲート数の目安。2〜4 文>

## 使い方

- `<関数の書き方>`: <意味、引数と戻り値、ビットの順番 (Qiskit はリトルエンディアン: 量子ビット 0 が最下位ビット)>
<public API ごとに 1 行>

## 注意

- <前提条件、状態ベクトルで厳密にシミュレートするので量子ビットが多いと遅いこと、未対応のこと>
- 依存: Python 3.12、numpy、Qiskit 2.x (高水準のアルゴリズム部品は使わず、基本ゲートで組んでいる)

## テスト

[`{{tdir}}/`]({{tdir_link}}) にジェネレータ・解答・愚直解 (Python) がある。<愚直解は何をしているか>。<gen が含む端のケース>。

# Specification
{{spec}}

# Library
{{library}}

# gen.py (header)
{{gen_head}}

# naive.py (header)
{{naive_head}}
