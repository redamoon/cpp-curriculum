# Week 01：基本文法

制作物：CLI電卓・数当てゲーム

文法は [01 基礎](../../docs/syntax/01-basics.md) と [02 制御構文と関数](../../docs/syntax/02-control-flow-and-functions.md) を参照する。学習項目は[ロードマップ](../../docs/roadmap.md)を参照。

## 動かし方

リポジトリのルートでビルドする。

```bash
cmake --preset debug
cmake --build --preset debug
./build/debug/lessons/01-basics/hello
./build/debug/lessons/01-basics/calculator
./build/debug/lessons/01-basics/guess
```

`CMakeLists.txt` の `add_executable` が、各 `.cpp` を実行ファイルにする。

## hello.cpp

実行は `main` から始まる。`std::cout` で1行出して、`return 0` で正常終了する。文の末尾には `;` が必要で、`std::` は標準ライブラリの名前空間。

## calculator.cpp

空白区切りで `10 / 4` のように読み、四則演算の結果を出す。

### 関数

`add`、`sub`、`mul`、`div` は `double` を2つ受け取り、計算結果を返す。電卓では `double` を使う。`int` 同士の `7 / 2` は小数が切り捨てられて `3` になり、`7 / 2.0` は `3.5` になる。

### 入力

`double a{}` の `{}` は `0.0` で初期化する。初期化しないローカル変数を読むと未定義動作になる。

`std::cin >> a >> op >> b` は空白で区切って3つ読む。`if (!(std::cin >> ...))` は、読み込みに失敗したとき真になる。失敗したら `std::cerr` に出して `return 1` する。

### 分岐

`switch (op)` で演算子を振り分ける。`switch` に使えるのは `char` などの整数で、文字列は使えない。`break` を忘れると、次の `case` も実行される。知らない演算子は `default` でエラーにする。

### ゼロ除算

`/` のとき、割る数が `0` なら `div` を呼ばない。整数を `0` で割るのは未定義動作なので、割る前に確認する。

## guess.cpp

1〜100 の整数を1つ決め、当たるまで予想を繰り返す。

### 乱数

`<random>` の `std::mt19937` が乱数生成器、`std::uniform_int_distribution<int> dist(1, 100)` が 1 以上 100 以下の一様分布。`dist(rng)` で1つ取り出す。`const int answer` は、ゲーム中に変えない。

### ループ

`while (true)` は `break` まで繰り返す。毎回 `int guess{}` を読み、`tries` を1増やす。整数以外ならメッセージを出して `return 1` する。

### 大小

`guess < answer` なら「もっと大きい」、`guess > answer` なら「もっと小さい」と出す。等しいときは正解で、試行回数を出して `break` する。

エラーメッセージは、電卓が `std::cerr`、数当てが `std::cout` に出している。標準エラーに分けるときは `std::cerr` を使う。
