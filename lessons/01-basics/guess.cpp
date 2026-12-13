#include <iostream>
#include <random>

int main() {
    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(1, 100);
    const int answer = dist(rng);

    int tries = 0;
    while (true) {
        int guess{};
        std::cout << "1 ~100の数: ";
        if (!(std::cin >> guess)) {
            std::cout << "入力が不正です\n";
            return 1;
        }
        tries++;

        if (guess < answer) {
            std::cout << "もっと大きい\n";
        } else if (guess > answer) {
            std::cout << "もっと小さい\n";
        } else {
            std::cout << "正解 " << tries << "回\n";
            break;
        }
    }
}