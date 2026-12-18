title: Suffix Automaton
lead: 文字列のすべての部分文字列を受理する最小のオートマトンを、1 文字ずつ足しながら作る。状態は 2N 個未満。
source: String/suffix-automaton.hpp
complexity: O(N · 文字の種類)

## 定義
文字列 s の部分文字列をちょうど全部受け付ける最小の決定性オートマトンを Suffix Automaton という。各状態は「s の中で現れる位置 (終わる位置の集合) が同じ部分文字列の集まり」を表し、len はその中でいちばん長いものの長さである。link は、いちばん長いものの接尾辞のうち、現れる位置が増える最初のものの状態を指す。

文字 c を足すときは、全体を表す新しい状態 cur を作る。直前の全体の状態 last から link をたどり、c の遷移がない状態には c → cur を張る。c の遷移がある状態 p で止まったら、その遷移先 q が「p の文字列 + c」だけを表す (len[p] + 1 = len[q]) なら link[cur] = q。そうでなければ q を複製した clone を作って分ける。異なる部分文字列の個数は、全状態の len[v] - len[link[v]] の和になる。

## 疑似コード
init|状態 0 (空文字列) だけ。last ← 0
new|文字 c を足す: 新しい状態 cur (len = len[last] + 1) を作る
walk|    p ← last から link をたどり、c の遷移がない状態に c → cur を張る
root|    p が尽きたら: link[cur] ← 0
same|    q ← p の c の遷移先。len[p] + 1 = len[q] なら: link[cur] ← q
clone|    そうでなければ: q を複製した clone (len = len[p] + 1) を作り、p から link をたどって c → q を c → clone に付け替える。link[q] ← link[cur] ← clone
last|    last ← cur

## 用語
len[v]: 状態 v が表す部分文字列のうち、いちばん長いものの長さ。
link[v]: v のいちばん長い文字列の接尾辞で、v に入らない最長のものの状態。

## 凡例
node cur: いま作った状態
node active: link をたどっている状態
edge now: いま張った遷移
edge alt: link

## 問題
- [Library Checker - Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) このページの最後に出す値
- [Library Checker - Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) もう一方の文字列で遷移をたどる
- [ABC362 G - Count Substring Query](https://atcoder.jp/contests/abc362/tasks/abc362_g) 状態ごとの出現回数を数える

## 実装
Input: Viz.parseWords(text, { min: 1, max: 1, maxLen: 8 }); Viz.fail('英小文字で書いてください') unless /^[a-z]+$/. parse returns the string. inputHelp: 英小文字の文字列を 1 つ (8 文字まで)。
Presets: 基本の例 (abcbc); 同じ文字 (aaaa); 複製が起きる (abbb).
Random: Viz.randomWord(Viz.rand(4, 6), 'ab').
States: { len, link, next: map char -> state }, state 0: len 0, link -1. The standard algorithm as in the pseudo-code; the clone copies next and link of q.
Views: graph 'オートマトン (実線は遷移、点線は link)' (directed; nodes = states, label = state id, sub = len; edges: every transition p → q with label = the character (state 'now' if made or redirected in this step), then every link v → link[v] for v >= 1 with state 'alt'; node 'cur' for cur and clone of this step, 'active' for p being walked); table 's' (head = positions, row s with the characters added so far, the last one 'cur'? no: use plain cells); list '異なる部分文字列の個数' (one item: Σ len[v] - len[link[v]] so far).
Steps: first at [init] `状態 0 (空文字列) だけから始める。`; per character at [new] `文字 ${c} を足す。状態 ${cur} (len ${len}) を作る。`; per added transition at [walk] `状態 ${p} には ${c} の遷移がないので、${c} → ${cur} を張る。`; then at [root] `link をたどり終えたので、link[${cur}] = 0。`, or at [same] `状態 ${p} の ${c} の遷移先は ${q}。len が ${len[p]} + 1 = ${len[q]} なので、link[${cur}] = ${q}。`, or at [clone] `状態 ${p} の ${c} の遷移先 ${q} は len が ${len[q]} で合わない。複製 ${clone} (len ${len}) を作り、遷移を付け替える。`; at [last] `last を ${cur} にする。異なる部分文字列は ${count} 個。`
Result: the number of distinct non-empty substrings.

## 愚直解
input: the string. Put every substring s.slice(i, j) (i < j) into a Set. Result: its size.
