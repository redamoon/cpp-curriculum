# 04 参照・ポインタ・メモリ

## 参照とポインタ

| | 参照 `T&` | ポインタ `T*` |
|---|---|---|
| 意味 | 既存のオブジェクトの別名 | アドレスを持つ値 |
| 空の状態 | ない | `nullptr` |
| 指す先の変更 | できない | できる |
| 値へのアクセス | そのまま | `*p`、`p->member` |

```cpp
#include <iostream>

int main() {
    int a = 1;
    int b = 2;

    int& ref = a;
    ref = b;  // 参照先は a のまま。a に 2 を代入する
    std::cout << a << '\n';  // 2

    int* p = &a;  // & はアドレスを取り出す
    *p = 10;      // * は指す先にアクセスする
    std::cout << a << '\n';  // 10

    p = &b;  // 指す先を変えられる
    std::cout << *p << ' ' << p << '\n';

    p = nullptr;
    if (p == nullptr) {
        std::cout << "empty\n";
    }
}
```

必ず対象がある場合は参照、対象がない場合もあるならポインタを使うのが基本。

## const の位置

```cpp
int main() {
    int a = 1;
    int b = 2;

    const int* p1 = &a;  // 指す先を p1 経由で変更できない
    p1 = &b;

    int* const p2 = &a;  // p2 の指す先を変えられない
    *p2 = 3;

    const int& r = a;  // r 経由で変更できない
    return *p1 + r - 5;
}
```

## スタックとヒープ、生存期間

- ローカル変数は、ブロックを抜けると自動的に破棄される。
- 動的に確保したオブジェクトは、所有者が解放するまで残る。
- GCはない。通常は `std::vector` やスマートポインタに解放を任せ、`new` / `delete` は直接書かない。

次の関数は、破棄されるローカル変数の参照を返すので**書いてはいけない**。

```text
int& bad() {
    int x = 1;
    return x;  // 関数を抜けると x は存在しない
}
```

## RAII

オブジェクトの生成時に資源を確保し、破棄時に解放する仕組み。例外や途中の `return` があっても、通常のスコープを抜ける処理では解放される。

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream file("data.txt");
    if (!file) {
        std::cout << "開けません\n";
        return 0;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << '\n';
    }
}  // ここで自動的に閉じられる
```

## スマートポインタ

| 型 | 所有の仕方 |
|---|---|
| `std::unique_ptr<T>` | 所有者は1つ。まずはこれを検討する |
| `std::shared_ptr<T>` | 複数で共有し、最後の所有者がいなくなると解放する |
| `std::weak_ptr<T>` | 所有せずに `shared_ptr` の対象を参照する。循環参照を避ける |

```cpp
#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(42);
    auto next = std::move(owner);  // 所有権を移す（コピーはできない）
    std::cout << (owner == nullptr) << ' ' << *next << '\n';  // 1 42

    auto first = std::make_shared<int>(7);
    {
        auto second = first;
        std::cout << first.use_count() << '\n';  // 2
    }
    std::cout << first.use_count() << '\n';  // 1

    std::weak_ptr<int> weak = first;
    if (auto locked = weak.lock()) {  // 使う間だけ shared_ptr にする
        std::cout << *locked << '\n';
    }
}
```

## メモリの誤りを見つける

解放後のアクセスや範囲外アクセスは、動いているように見える場合がある。サニタイザーを有効にして確認する。

```bash
clang++ -std=c++20 -g -Wall -Wextra -fsanitize=address,undefined main.cpp -o main
./main
```

サニタイザーが検出できるのは、実行して通った処理の誤り。すべての誤りを見つけられるわけではない。
