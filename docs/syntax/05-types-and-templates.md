# 05 型を作る

## struct と class

違いは、指定がない場合の公開範囲（`struct` は `public`、`class` は `private`）。データをまとめるだけなら `struct`、内部の状態を守るなら `class` を使うことが多い。

```cpp
#include <iostream>

struct Point {
    int x{};
    int y{};
};

class Counter {
public:
    explicit Counter(int start) : value_{start} {}  // コンストラクター

    void increment() { ++value_; }
    int value() const { return value_; }  // const：状態を変更しない

private:
    int value_;
};

int main() {
    Point p{1, 2};
    Counter c{10};
    c.increment();
    std::cout << p.x << ',' << p.y << ' ' << c.value() << '\n';
}  // 定義の最後の ; を忘れない
```

## enum class

```cpp
#include <iostream>

enum class OpCode { Mov, Add, Halt };

const char* name(OpCode op) {
    switch (op) {
        case OpCode::Mov:
            return "MOV";
        case OpCode::Add:
            return "ADD";
        case OpCode::Halt:
            return "HALT";
    }
    return "?";
}

int main() { std::cout << name(OpCode::Add) << '\n'; }
```

`enum class` は整数に自動変換されない。必要な場合は `static_cast<int>(op)` と書く。

## テンプレート

TypeScriptのジェネリクスに近い。ただし、使った型ごとにコンパイル時にコードが作られる。

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T max_of(T a, T b) {
    return a < b ? b : a;
}

template <typename T>
class Stack {
public:
    void push(const T& v) { items_.push_back(v); }
    void pop() { items_.pop_back(); }  // 空のときに呼ばない
    const T& top() const { return items_.back(); }
    bool empty() const { return items_.empty(); }

private:
    std::vector<T> items_;
};

int main() {
    std::cout << max_of(1, 2) << '\n';
    std::cout << max_of<std::string>("abc", "abd") << '\n';

    Stack<int> s;
    s.push(1);
    s.push(2);
    std::cout << s.top() << '\n';  // 2
    s.pop();
    std::cout << s.top() << '\n';  // 1
}
```

テンプレートを複数のファイルで使う場合、定義は通常ヘッダーに書く。

## optional：値がないことを表す

TypeScriptの `T | undefined` に近い。

```cpp
#include <iostream>
#include <optional>

std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

int main() {
    if (auto result = divide(10, 2)) {
        std::cout << *result << '\n';  // 5
    }
    std::cout << divide(1, 0).value_or(-1) << '\n';  // -1
}
```

空の `optional` に `*` でアクセスするのは未定義動作。先に値があるか確認する。

## 例外

```cpp
#include <iostream>
#include <stdexcept>

int parse_positive(int n) {
    if (n <= 0) {
        throw std::invalid_argument("正の数が必要です");
    }
    return n;
}

int main() {
    try {
        parse_positive(-1);
    } catch (const std::exception& e) {  // const 参照で受け取る
        std::cerr << e.what() << '\n';
    }
}
```
