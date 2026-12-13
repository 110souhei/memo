# Trie (文字列の多重集合)

コード: [`String/trie.hpp`](../../String/trie.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

'a'..'z' からなる文字列の多重集合を trie で持つ。各ノードに「そこで終わる文字列の個数」と「そこを通る文字列の個数 (部分木の個数)」を持たせ、接頭辞の個数や辞書順 k 番目を求める。ノードは `vector` に並べ、子は 26 個の添字で持つ。

## 使い方

```cpp
Trie tr;
tr.insert("abc");
tr.insert("ab");
tr.insert("abc");
tr.count("abc");          // 2
tr.count_prefix("ab");    // 3
tr.kth(0);                // "ab" (0-indexed、重複も数える)
tr.erase("abc");          // true (1 個だけ消す)
tr.size();                // 2
```

- `insert` / `erase` / `count` / `count_prefix`: O(|s|)
- `kth(k)`: O(26 × |答え|)。`k < size()` で呼ぶ

## 注意

- 消してもノードは残る。ノード 1 個あたり約 112 バイトで、追加した文字数の合計ぶん使う (10^6 文字で約 112 MB)
- 'a'..'z' 以外の文字は扱えない

## テスト

`test/trie/`: 1〜3 種類の文字で長さ 1〜3 の文字列を追加・削除し、個数・接頭辞の個数・k 番目・全体の個数を `multiset<string>` と比べる。`gen <seed> big` は 26 種類の文字、長さ 1〜20、2×10^5 回の操作。
