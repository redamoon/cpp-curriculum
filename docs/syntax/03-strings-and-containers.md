# 03 文字列とコンテナ

| 型 | TypeScriptで近いもの | 特徴 |
|---|---|---|
| `std::string` | `string` | 内容を変更できる |
| `std::array<T, N>` | タプル・固定長配列 | 要素数が固定 |
| `std::vector<T>` | `Array` | 要素数を増減できる。まずはこれを使う |
| `std::map<K, V>` | `Map` | キーの順に並ぶ |
| `std::unordered_map<K, V>` | `Map` | ハッシュ表。順序は保証されない |

## string

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "Hello";
    s += ", World";

    std::cout << s.size() << '\n';        // 12（バイト数）
    std::cout << s.substr(0, 5) << '\n';  // Hello
    if (s.find("World") != std::string::npos) {
        std::cout << "found\n";
    }

    std::cout << std::stoi("42") + 1 << '\n';      // 文字列 → 数値
    std::cout << std::to_string(42) + "!" << '\n';  // 数値 → 文字列
}
```

- `'a'` は `char`、`"a"` は文字列。
- `size()` は文字数ではなくバイト数。UTF-8の日本語は、多くの文字が3バイトになる。
- `std::stoi` は変換できないと例外を投げる。

## array と vector

```cpp
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::array<int, 3> fixed{1, 2, 3};
    std::vector<int> v{1, 2, 3};

    v.push_back(4);  // 末尾に追加
    v.pop_back();    // 末尾を削除
    v[0] = 10;

    std::cout << fixed.size() << ' ' << v.size() << '\n';
    std::cout << v.at(0) << '\n';  // at は範囲外だと例外を投げる

    std::vector<int> copy = v;  // 中身もコピーされる
    copy[0] = 99;
    std::cout << v[0] << '\n';  // 10
}
```

- `v[i]` は範囲を確認しない。範囲外アクセスは未定義動作。
- `push_back` などで容量が増えると、要素を指していた参照・ポインタ・イテレーターは無効になる。

## map

```cpp
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> ages{{"alice", 30}};
    ages["bob"] = 25;

    if (ages.contains("alice")) {  // C++20
        std::cout << ages.at("alice") << '\n';
    }
    for (const auto& [name, age] : ages) {  // 構造化束縛
        std::cout << name << ": " << age << '\n';
    }
}
```

`ages["carol"]` は読むだけでも、キーがなければ要素を追加する。存在の確認には `contains` か `find` を使う。

## よく使うアルゴリズム

```cpp
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> v{3, 1, 4, 1, 5};

    std::ranges::sort(v);  // 1 1 3 4 5
    auto it = std::ranges::find(v, 4);
    if (it != v.end()) {
        std::cout << "index: " << (it - v.begin()) << '\n';  // 3
    }
    std::cout << std::ranges::count(v, 1) << '\n';          // 2
    std::cout << std::accumulate(v.begin(), v.end(), 0) << '\n';  // 14
}
```
