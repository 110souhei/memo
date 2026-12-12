Write the Japanese documentation of the library `{{lib}}`. Use plain form (常体: 〜する、〜である) and short sentences. Do not invent features that the code does not have. No LaTeX: write formulas and ranges in backticks (`O(N log N)`, `[l, r)`). No trailing spaces at line ends.

Output Markdown with exactly this structure and nothing else:

# <日本語のライブラリ名。例: 「二部マッチング (Hopcroft-Karp)」「区間の和集合の面積」>

## 説明

<何ができるか、どういう問題で使うか、アルゴリズムの要点、計算量。2〜4 文>

## 使い方

- `<構築や関数の書き方>`: <意味と引数の前提 (0-indexed、半開区間など)>。O(...)
<public API ごとに 1 行>

## 注意

- <値の範囲、前提条件、未対応のこと>
- 速度: {{perf_note}}

## テスト

[`{{tdir}}/`]({{tdir_link}}) にジェネレータ・解答・愚直解がある。<愚直解は何をしているか>。<gen が含む端のケース>。

# Specification
{{spec}}

# Library
{{library}}

# gen.cpp (header)
{{gen_head}}

# naive.cpp (header)
{{naive_head}}
