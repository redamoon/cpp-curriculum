# C++ 基本構文まとめ

後から読み返すための、C++20の基本構文の整理。TypeScriptと違う点を中心に注意点を添える。

| ページ | 内容 | 対応する週 |
|---|---|---|
| [01 基礎](01-basics.md) | プログラムの形、型、変数、演算子、入出力 | Week 01〜02 |
| [02 制御構文と関数](02-control-flow-and-functions.md) | 条件分岐、ループ、関数、ラムダ式 | Week 01 |
| [03 文字列とコンテナ](03-strings-and-containers.md) | `string`、`array`、`vector`、`map`、アルゴリズム | Week 04 |
| [04 参照・ポインタ・メモリ](04-references-pointers-memory.md) | 参照、ポインタ、生存期間、スマートポインタ | Week 03 |
| [05 型を作る](05-types-and-templates.md) | `struct`、`class`、`enum class`、テンプレート、`optional` | Week 04 |

## サンプルの動かし方

各ページのC++コードは、1つのブロックだけで実行できる。`main.cpp` に貼り付けて次を実行する（リポジトリの外か、`build/` の中で試すとよい）。

```bash
clang++ -std=c++20 -Wall -Wextra -g main.cpp -o main
./main
```

より詳しく調べるときは[参考リソース](../resources.md)の cpprefjp などを参照する。
