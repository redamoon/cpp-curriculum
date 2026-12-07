# 01 基礎

## プログラムの形

```cpp
#include <iostream>  // 使う機能のヘッダーを読み込む

// 実行は main 関数から始まる
int main() {
    std::cout << "Hello" << '\n';
    return 0;  // 0 は正常終了。main では省略できる
}
```

- 文の末尾には `;` が必要。
- `std::` は標準ライブラリの名前空間。
- コメントは `//` と `/* */`。

## 型と変数

| 型 | 内容 | 例 |
|---|---|---|
| `bool` | 真偽値 | `true` |
| `char` | 1バイトの文字 | `'A'` |
| `int` | 整数（Macでは32bit） | `42` |
| `double` | 浮動小数点数 | `3.14` |
| `std::size_t` | サイズや要素数（符号なし） | `sizeof(int)` |
| `std::int32_t` / `std::uint8_t` など | 幅が決まった整数（`<cstdint>`） | `255` |

```cpp
#include <cstdint>
#include <iostream>

int main() {
    int count = 10;
    double rate{0.5};      // {} は値が失われる変換をエラーにする
    auto total = 100;      // 型推論（int）
    const int limit = 5;   // 変更できない
    constexpr int kb = 1024;  // コンパイル時に決まる定数
    std::uint8_t byte = 255;

    count += 1;
    std::cout << count << ' ' << rate << ' ' << total << ' ' << limit << ' ' << kb << '\n';
    // uint8_t は文字として出力されるので、数値で見るときは変換する
    std::cout << static_cast<int>(byte) << '\n';
}
```

**注意**
- ローカル変数の `int x;` は初期化されない。値を読むと未定義動作になるので、`int x{};` のように必ず初期化する。
- 符号付き整数のオーバーフローは未定義動作。符号なし整数は一周して戻る。
- `char`、`int` などのサイズは環境に依存する。`sizeof` で確認できる。

## 演算子と型変換

```cpp
#include <iostream>

int main() {
    std::cout << 7 / 2 << '\n';    // 3（整数同士は切り捨て）
    std::cout << 7 % 2 << '\n';    // 1（余り）
    std::cout << 7 / 2.0 << '\n';  // 3.5
    int a = 7;
    std::cout << static_cast<double>(a) / 2 << '\n';  // 3.5（明示的な変換）

    unsigned int bits = 0b1010;
    std::cout << (bits & 0b0010) << '\n';  // AND: 2
    std::cout << (bits | 0b0001) << '\n';  // OR: 11
    std::cout << (bits ^ 0b1111) << '\n';  // XOR: 5
    std::cout << (bits << 1) << '\n';      // 左シフト: 20
    std::cout << std::hex << 255 << std::dec << '\n';  // ff
}
```

- 比較は `==` と `!=`。TypeScriptの `===` はない。
- 論理演算は `&&`、`||`、`!`。
- 整数を0で割るのは未定義動作。割る前に確認する。

## 標準入出力

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age{};

    std::cout << "名前と年齢: ";
    if (!(std::cin >> name >> age)) {  // 読み込みの失敗を確認する
        std::cerr << "入力が不正です\n";
        return 1;
    }
    std::cout << name << " (" << age << ")\n";
}
```

- `std::cin >> x` は空白で区切って読む。1行全体は `std::getline(std::cin, line)` で読む。
- エラーの出力には `std::cerr` を使う。
