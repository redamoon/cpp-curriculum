# C++ × Computer Science 学習ロードマップ for Mac

## 目的

Web開発経験を活かし、C++20を通じてメモリ、CPU、コンパイラ、OSの仕組みを理解する。CLIで実装し、テストを追加してからQtで可視化する。

- 対象：C++初心者
- 環境：macOS（Apple Siliconを主に想定。Intel Macでも基礎課題は実施可能）
- 期間：12週間を目安に、発展課題は半年〜1年かけて取り組む
- 学習時間：1日30〜60分
- 記録：Obsidian / GitHub

## 1. 技術スタック

| 項目 | 技術 |
|---|---|
| 言語 | C++20 |
| コンパイラ | Apple Clang |
| エディタ | VSCode / Qt Creator |
| デバッガ | LLDB / CodeLLDB |
| ビルド | CMake / Ninja |
| パッケージ管理 | Homebrew |
| GUI | Qt 6 / Qt Widgets / Qt Quick / QML |
| テスト | GoogleTest |
| DB（発展） | SQLite |
| バージョン管理 | Git / GitHub |

## 3. TypeScriptとの比較

| 項目 | TypeScript | C++ |
|---|---|---|
| 実行 | JSへ変換しランタイムで実行 | 主にネイティブコードにコンパイル |
| 数値 | number / bigint | int / doubleなど |
| メモリ | GC | RAII・オブジェクトの生存期間 |
| 配列 | Array | std::vector / std::array |
| 文字列 | string | std::string |
| 並行処理 | イベントループ・Worker | std::threadなど |

通常の実装では標準コンテナやスマートポインタを優先し、new/deleteは仕組みを理解するために学ぶ。

## 4. 12週間のロードマップ

各週の制作物は最小限の機能を完成させることを目標にする。難しい週は分割・延長する。

### Week 01：基本文法 — CLI電卓・数当てゲーム
- [ ] 変数、定数、型、演算子、標準入出力
- [ ] 条件分岐、ループ、関数
- [ ] 四則演算とゼロ除算の処理
- [ ] 数当てゲーム

### Week 02：数値とビット — 数値変換ツール
- [ ] 2進数、10進数、16進数、2の補数
- [ ] ビット演算、シフト、整数の範囲
- [ ] エンディアン
- [ ] 数値を入力して各表現を表示する

### Week 03：ポインタとメモリ — メモリ観察ツール
- [ ] ポインタ、参照、const、nullptr
- [ ] スタック・ヒープ、オブジェクトの生存期間
- [ ] RAII、unique_ptr、shared_ptr
- [ ] sizeof、アドレス、バイト表現を観察する

### Week 04：データ構造 — 簡易コンテナ
- [ ] std::vector、std::array、std::string、std::map
- [ ] クラス、構造体、テンプレートの基礎
- [ ] スタック、キュー、連結リスト
- [ ] 探索、ソート、計算量
- [ ] 簡易Stackを自作する（Vector自作は発展）

### Week 05：ビルドとテスト
- [ ] ヘッダーとソースの分割、名前空間
- [ ] CMake、ライブラリ、GoogleTest
- [ ] LLDB、AddressSanitizer、UndefinedBehaviorSanitizer
- [ ] 既存の制作物に単体テストを追加する

### Week 06：GUI — Qt電卓・ライフゲーム
- [ ] Qt Widgets、Signal/Slot、イベントループ
- [ ] Qt Quick / QMLの基礎
- [ ] CLI電卓のコアロジックを再利用する
- [ ] ライフゲームの描画、開始・停止、世代更新（発展）

### Week 07：バイナリエディタ
- [ ] ファイルストリーム、バイト配列
- [ ] ASCII、UTF-8、16進数表示
- [ ] ファイルを読み込み、オフセットと内容を表示する
- [ ] Qtで表示する

### Week 08：メモリビジュアライザー
- [ ] アライメント、パディング、メモリレイアウト
- [ ] 自プログラムの有効なオブジェクトや仮想メモリ領域を可視化する
- [ ] アドレス、バイト、数値表現の表示

### Week 09：論理回路 — ALUシミュレーター
- [ ] NAND、AND、OR、NOT、XOR
- [ ] 半加算器、全加算器、マルチプレクサ
- [ ] 小さなALUを実装する

### Week 10：仮想CPU
- [ ] レジスタ、RAM、プログラムカウンタ
- [ ] Fetch / Decode / Execute
- [ ] MOV、ADD、HALTなど最小限の命令を実装する
- [ ] ステップ実行とレジスタ表示

### Week 11：簡易アセンブラ
- [ ] オペコード、オペランド、ラベル
- [ ] 字句解析、シンボルテーブル
- [ ] 独自アセンブリを仮想CPUの命令に変換する

### Week 12：仮想マシン・統合
- [ ] スタックマシン、バイトコード
- [ ] PUSH、POP、ADD、HALT
- [ ] 完成したモジュールをGUIへ統合する
- [ ] READMEと学習記録を整理する

## 5. CMakeの基本

`CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.20)
project(CppLearning LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(main main.cpp)
target_compile_options(main PRIVATE -Wall -Wextra)
```

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/main
```

GoogleTestは公式Quickstartに沿って導入し、CTestから実行する。

```bash
ctest --test-dir build --output-on-failure
```

## 6. MacでGUI開発

WPFはWindows専用の.NET向けフレームワークなので、MacでC++を学ぶ今回はQtを採用する。最初はQt Widgets、次に宣言的なQMLを学ぶ。

### Qt Widgetsの最小例

```cpp
#include <QApplication>
#include <QPushButton>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QPushButton button("Hello Qt");
    button.resize(300, 100);
    button.show();
    return app.exec();
}
```

```cmake
cmake_minimum_required(VERSION 3.20)
project(HelloQt LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(hello_qt main.cpp)
target_link_libraries(hello_qt PRIVATE Qt6::Widgets)
```

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
./build/hello_qt
```

CLI用とは別ディレクトリで実施する。配布用のmacOSアプリバンドルや署名、Qtのライセンスは発展課題とする。

## 7. 制作題材一覧

| 題材 | 学習内容 | 難易度（目安） |
|---|---|---|
| 電卓 | 型・関数 | ★☆☆☆☆ |
| 数当てゲーム | 条件分岐・乱数 | ★☆☆☆☆ |
| 数値変換 | ビット演算 | ★☆☆☆☆ |
| ライフゲーム | 二次元配列・描画 | ★★☆☆☆ |
| バイナリエディタ | バイト・ファイル | ★★☆☆☆ |
| テキストエディタ | 文字列・Undo/Redo | ★★★☆☆ |
| 画像加工 | RGB・行列 | ★★★☆☆ |
| メモリビジュアライザー | メモリ・アドレス | ★★★☆☆ |
| システムモニター | macOS API・プロセス | ★★★☆☆ |
| 論理回路シミュレーター | 論理ゲート・ALU | ★★★☆☆ |
| HTTPサーバー | ソケット・通信 | ★★★★☆ |
| CPUエミュレーター | 命令セット | ★★★★☆ |
| アセンブラ・VM | 命令変換・実行 | ★★★★☆ |
| コンパイラ | AST・コード生成 | ★★★★★ |
| DBエンジン | B木・永続化 | ★★★★★ |

## 8. 重点制作プロジェクト

### 8.1 バイナリエディタ（最初の本格制作）
- [ ] ファイルを開く
- [ ] オフセット・16進数・ASCIIを表示する
- [ ] バイト単位で編集する
- [ ] 別名保存する
- [ ] 検索・Undo/Redo（発展）

```text
Offset     Hexadecimal               ASCII
00000000   48 65 6C 6C 6F 20 57 6F   Hello Wo
00000008   72 6C 64 21               rld!
```

### 8.2 ライフゲーム
- [ ] 二次元グリッド、生存・死滅判定、世代更新
- [ ] ランダム配置、開始・停止、リセット、速度調整
- [ ] Qtで描画する

### 8.3 画像加工ツール（発展）
- [ ] PPM画像の読み込み・保存
- [ ] グレースケール、色反転、明るさ調整
- [ ] ぼかし、ヒストグラム、PNG/JPEG対応

### 8.4 システムモニター（発展）
- [ ] CPU・メモリ使用量、プロセス一覧
- [ ] ディスク・ネットワーク情報、リアルタイムグラフ
- [ ] Mach API、sysctl、libprocなどmacOS固有のAPIを学ぶ
- [ ] OS固有処理をコアロジックから分離する

### 8.5 CPUエミュレーター
- [ ] レジスタ、RAM、ALU、プログラムカウンタ
- [ ] 命令デコード、ステップ実行
- [ ] レジスタ・メモリの可視化
- [ ] ブレークポイント（発展）

独自命令セット案：MOV / ADD / SUB / AND / OR / XOR / LOAD / STORE / JMP / JZ / HALT。

```asm
MOV R0, 10
MOV R1, 20
ADD R0, R1
HALT
```

これは学習用の独自アセンブリであり、Macの実際のARM64命令とは異なる。

### Macの実際のアセンブリを観察する

```cpp
int add(int a, int b) { return a + b; }
```

```bash
clang++ -std=c++20 -O2 -S main.cpp -o main.s
cat main.s
```

Apple Siliconのネイティブ環境では `add w0, w0, w1` や `ret` などが観察できる場合がある。Intel Macではx86-64命令となる。出力はコンパイラや設定によって異なる。

## 9. 最終プロジェクト：Computer Science Studio

コンピュータサイエンスの仕組みを学習・実験・可視化するMac向けデスクトップアプリ。最初は数値変換とバイナリエディタを統合し、徐々に拡張する。

| モジュール | 機能 |
|---|---|
| Number System | 進数変換 |
| Bit Operations | ビット演算 |
| Data Structures | データ構造の可視化 |
| Algorithms | 探索・ソート |
| Hex Editor | バイナリ表示・編集 |
| Memory Viewer | メモリの可視化 |
| Game of Life | セル・オートマトン |
| Logic Gates | 論理回路 |
| CPU Emulator | 仮想CPU |
| Assembler | 命令変換 |
| Virtual Machine | バイトコード実行 |
| Image Processing | 画像処理（発展） |
| System Monitor | Macのシステム情報（発展） |
| Compiler | 独自言語（発展） |

```mermaid
flowchart TD
    CLI[CLI] --> Core[C++ Core Libraries]
    GUI[Qt Widgets / QML] --> Core
    Test[GoogleTest] --> Core
    Core --> Infra[Infrastructure]
    Infra --> File[File System]
    Infra --> DB[SQLite]
    Infra --> OS[macOS API]
```

### ディレクトリ構成（最終形の案）

```text
computer-science-studio/
├── CMakeLists.txt
├── README.md
├── apps/
│   ├── cli/
│   └── desktop/
│       ├── src/
│       └── qml/
├── libs/
│   ├── number-system/
│   ├── binary/
│   ├── memory/
│   ├── data-structures/
│   ├── logic-gates/
│   ├── cpu/
│   ├── assembler/
│   └── vm/
├── lessons/
├── tests/
├── docs/
└── .github/workflows/
```

最初から全ディレクトリを作らず、必要になった段階で追加する。コアは可能な限りQtに依存させない。

## 10. Nand to Tetrisとの並行学習

参考書：[コンピュータシステムの理論と実装 第2版（オライリー・ジャパン）](https://www.oreilly.co.jp/books/9784814400874/)

書籍のHDL、Hackアセンブリ、Jackを使う課題はそのまま実践し、C++ではシミュレーター、アセンブラ、VM、コンパイラなどを追加で実装する。

```mermaid
flowchart LR
    A[理論を読む] --> B[C++で実装]
    B --> C[テスト・デバッグ]
    C --> D[Qtで可視化]
    D --> E[Obsidianに記録]
    E --> A
```

## 11. 発展学習

- コンパイラ：Lexer、Parser、AST、意味解析、IR、コード生成
- OS：システムコール、プロセス、スレッド、排他制御、仮想メモリ、簡易シェル
- ネットワーク：TCP/IP、ソケット、HTTPサーバー
- DBエンジン：ページ管理、B+木、インデックス、WAL、トランザクション
- macOSアプリ配布：アプリバンドル、依存ライブラリ、署名、公証

## 13. Obsidianでの学習記録

```text
C++ Learning/
├── 00 - Roadmap.md
├── 01 - Environment.md
├── 02 - Fundamentals/
├── 03 - Memory/
├── 04 - Data Structures/
├── 05 - Qt/
├── 06 - Computer Architecture/
├── Projects/
├── Books/
└── Daily Notes/
```

### 学習記録テンプレート

- 学習日：
- 学習時間：
- Chapter：
- 制作課題：
- GitHub：

#### 学習したこと

#### TypeScriptとの違い

#### サンプルコード・実装内容

#### エラーと解決方法

#### 自分の言葉で説明する

#### 疑問点・次回の学習

関連ノート：[[C++]] / [[Computer Science]] / [[Memory Management]] / [[Qt]]

#Cplusplus #ComputerScience #低レイヤ #個人開発 #macOS

## 14. 最終ゴール

C++の文法を覚えるだけではなく、コンピュータがどのようにプログラムを実行し、データを保持し、命令を処理するかを理解する。理論・実装・テスト・可視化を繰り返し、Computer Science Studioを長期的な個人開発プロジェクトとして育てる。

---

- 環境構築：[setup-macos.md](setup-macos.md)
- 参考リソース：[resources.md](resources.md)
