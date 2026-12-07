# cpp-curriculum

macOSでC++20とコンピュータサイエンスの基礎を学ぶためのリポジトリ。CLIで実装し、テストを追加してからQtで可視化する。

## クイックスタート

```bash
brew install cmake ninja
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

詳しくは[環境構築](docs/setup-macos.md)を参照。

## カリキュラム

| Week | テーマ | 制作物 |
|---|---|---|
| 01 | [基本文法](lessons/01-basics/) | CLI電卓・数当てゲーム |
| 02 | [数値とビット](lessons/02-number-system/) | 数値変換ツール |
| 03 | [ポインタとメモリ](lessons/03-memory/) | メモリ観察ツール |
| 04 | [データ構造](lessons/04-data-structures/) | 簡易コンテナ |
| 05 | [ビルドとテスト](lessons/05-build-and-test/) | 既存の制作物への単体テスト追加 |
| 06 | [GUI](lessons/06-qt/) | Qt電卓・ライフゲーム |
| 07 | [バイナリエディタ](lessons/07-hex-editor/) | バイナリエディタ |
| 08 | [メモリビジュアライザー](lessons/08-memory-visualizer/) | メモリビジュアライザー |
| 09 | [論理回路](lessons/09-logic-gates/) | ALUシミュレーター |
| 10 | [仮想CPU](lessons/10-cpu-emulator/) | 仮想CPU |
| 11 | [簡易アセンブラ](lessons/11-assembler/) | 独自アセンブリの変換器 |
| 12 | [仮想マシン・統合](lessons/12-virtual-machine/) | スタックマシンとGUI統合 |

## ディレクトリ

| パス | 内容 |
|---|---|
| `docs/` | ロードマップ、環境構築、[基本構文まとめ](docs/syntax/README.md)、参考リソース |
| `lessons/` | 週ごとの学習課題 |
| `projects/` | レッスンをまたぐ制作物 |
| `tests/` | GoogleTestによる単体テスト |
