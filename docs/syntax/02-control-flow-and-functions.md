# 02 制御構文と関数

## 条件分岐

```cpp
#include <iostream>

int main() {
    int score = 75;
    if (score >= 80) {
        std::cout << "A\n";
    } else if (score >= 60) {
        std::cout << "B\n";
    } else {
        std::cout << "C\n";
    }

    char op = '+';
    switch (op) {
        case '+':
            std::cout << "add\n";
            break;  // 忘れると次の case も実行される
        case '-':
            std::cout << "sub\n";
            break;
        default:
            std::cout << "unknown\n";
    }

    const char* parity = (score % 2 == 0) ? "even" : "odd";
    std::cout << parity << '\n';
}
```

`switch` に使えるのは整数、`char`、列挙型など。文字列は使えない。

## ループ

```cpp
#include <iostream>
#include <vector>

int main() {
    for (int i = 0; i < 3; ++i) {
        std::cout << i << '\n';
    }

    std::vector<int> values{10, 20, 30};
    for (const auto& v : values) {  // TypeScript の for...of に近い
        std::cout << v << '\n';
    }

    int n = 3;
    while (n > 0) {
        --n;
    }

    do {
        ++n;
    } while (n < 3);  // 本体は必ず1回実行される
}
```

`break` でループを抜け、`continue` で次の繰り返しに進む。

## 関数

```cpp
#include <iostream>
#include <string>

int add(int a, int b);  // 宣言：使う前に必要

void greet(const std::string& name, const std::string& prefix = "Hello") {
    std::cout << prefix << ", " << name << '\n';
}

// 同じ名前で引数が違う関数を定義できる（オーバーロード）
double add(double a, double b) { return a + b; }

int main() {
    std::cout << add(1, 2) << '\n';
    std::cout << add(1.5, 2.0) << '\n';
    greet("C++");
    greet("C++", "Hi");
}

int add(int a, int b) { return a + b; }  // 定義
```

### 引数の渡し方

| 書き方 | 意味 | 使いどころ |
|---|---|---|
| `T x` | コピーを受け取る | `int` などの小さい型 |
| `const T& x` | コピーせずに読む | `string`、`vector` などを読むだけ |
| `T& x` | 呼び出し元を変更する | 呼び出し元を書き換える |

```cpp
#include <iostream>

void by_value(int x) {
    x = 100;  // 変わるのはコピーだけ
    std::cout << "inside: " << x << '\n';  // 100
}
void by_reference(int& x) { x = 100; }

int main() {
    int n = 1;
    by_value(n);
    std::cout << n << '\n';  // 1
    by_reference(n);
    std::cout << n << '\n';  // 100
}
```

TypeScriptのオブジェクトと違い、C++で `T x` に渡すとオブジェクト全体がコピーされる。

## ラムダ式

アロー関数に近い。`[]` に、外の変数の取り込み方を書く。

```cpp
#include <iostream>

int main() {
    int base = 10;
    auto by_copy = [base](int x) { return base + x; };  // コピーして取り込む
    auto by_ref = [&base](int x) { base += x; };        // 参照で取り込む

    by_ref(5);
    std::cout << base << '\n';        // 15
    std::cout << by_copy(1) << '\n';  // 11（作成時の値）
}
```

参照で取り込んだ変数より、ラムダ式を長く生存させない。
