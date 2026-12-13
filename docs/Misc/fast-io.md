# 高速入出力 (fread / fwrite)

コード: [`Misc/fast-io.hpp`](../../Misc/fast-io.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

与えられた入力を 64 KiB バッファで読み込み、文字列や整数を高速に取得する。出力は同様にバッファ化して最後に一括で書き出す。`cin`／`cout` を混用しない限り、10⁷ 個の整数を読み書きするケースで 0.81 秒程度で完了する。  
計算量は I/O のオーバーヘッドを除けば O(1) で呼び出しごとに処理され、シンプルな文字列操作で実装されている。

## 使い方

- `long long read_ll()`: 文字列から long long を取得する。負数も可能。O(1)（実際は数字長に比例するが固定範囲）  
- `int read_int()`: `read_ll()` を cast した値を返す。O(1)  
- `std::string read_string()`: 次の空白で区切られたトークンを取得する。O(長さ)  
- `char read_char()`: 次の空白以外の文字を取得する。O(1)  
- `void write(long long x)`: 文字列に変換して出力バッファに書き込む。O(長さ)  
- `void write(const std::string& s)`: 文字列をそのまま出力。O(長さ)  
- `void write_char(char c)`: 単一文字を出力。O(1)

## 注意

- 入力は 0-indexed と仮定し、半開区間は使用しない。  
- バッファリングにより、`fread`／`fwrite` は 64 KiB で行われる。  
- `cin`／`scanf`／`printf` と混用すると未定義動作になる。  
- 速度: 手元で 10⁷ integers read and written の最大ケース (`gen 1 big`) が 0.81 秒 (sol.cpp 全体)。

## テスト

[`test/fast-io/`](../../test/fast-io/) にジェネレータ・解答・愚直解がある。愚直解は `read_int()` で N を読み取り、`read_ll()` で N 個の整数を順に読み込み、`read_string()` で文字列 S、`read_char()` で文字 C を読み込み、それらを指定フォーマットで出力する。 `gen` が含む端のケースは N=0 と N=10⁷、負数の整数、最長文字列 10 文字、任意の文字 C がある。
