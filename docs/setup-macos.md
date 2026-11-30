# Macの環境構築

## Command Line Tools

```bash
xcode-select --install
```

インストール完了後に確認する。

```bash
uname -m
clang++ --version
xcode-select -p
```

`arm64` はApple Silicon、`x86_64` はIntel系の実行環境を示す。Rosetta利用時は表示が異なることがある。

## Homebrewと開発ツール

Homebrewが未導入なら https://brew.sh/ の手順に従う。初期のCLI学習には不要。

```bash
brew install cmake ninja
cmake --version
ninja --version
```

GUI学習時に追加する。

```bash
brew install qt
```

Homebrewのパスは固定せず `brew --prefix` を利用する（通常Apple Siliconは `/opt/homebrew`、Intelは `/usr/local`）。Qt Creatorは必要に応じて公式サイトから導入する。

## VSCode拡張機能

- [ ] C/C++（Microsoft）
- [ ] CodeLLDB
- [ ] CMake Tools

## Cursorを使う場合

MicrosoftのC/C++拡張の代わりに、AnysphereのC/C++拡張（内部でclangdを使用）を入れる。依存する拡張機能も一緒に導入される。

```bash
cursor --install-extension anysphere.cpptools
cursor --list-extensions
```

一覧に次の拡張機能があることを確認する。

- `anysphere.cpptools`
- `llvm-vs-code-extensions.vscode-clangd`
- `vadimcn.vscode-lldb`
- `ms-vscode.cmake-tools`

`.vscode/extensions.json` の推奨はVS Code向けなので、CursorではMicrosoft版（`ms-vscode.cpptools`）を除いて読み替える。

clangdはルートの `.clangd` の指定に従い、`build/debug/compile_commands.json` を読む。補完や定義ジャンプが効かない場合は、`cmake --preset debug` を実行してから、コマンドパレットの `clangd: Restart language server` を実行する。`sanitize` プリセットだけを構成しても、このファイルは更新されない。

## Hello World

```bash
mkdir -p ~/projects/cpp-learning/lesson01
cd ~/projects/cpp-learning/lesson01
touch main.cpp
code .
```

`code` が利用できない場合はVSCodeからフォルダを開く。

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!" << '\n';
    return 0;
}
```

```bash
clang++ -std=c++20 -Wall -Wextra -g main.cpp -o main
./main
```

```mermaid
flowchart LR
    A[ソースコード] --> B[プリプロセス]
    B --> C[コンパイル]
    C --> D[アセンブル]
    D --> E[リンク]
    E --> F[実行ファイル]
```

## デバッグとメモリ検査

```bash
lldb ./main
```

LLDB内で `breakpoint set --name main`、`run`、`next`、`frame variable`、`quit` を試す。

```bash
clang++ -std=c++20 -g -Wall -Wextra -fsanitize=address,undefined main.cpp -o main
./main
```

## このリポジトリでのビルド

リポジトリのルートで実行する。初回の構成時はGoogleTestをダウンロードするためネットワーク接続が必要。

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
./build/debug/lessons/01-basics/hello
```

AddressSanitizer / UndefinedBehaviorSanitizerを有効にする場合は、上のプリセット名を `sanitize` に置き換える。
