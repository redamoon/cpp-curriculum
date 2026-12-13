#include <iostream>

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double div(double a, double b) { return a / b; }

int main() {
    double a{};
    double b{};
    char op{};

    std::cout << "式を入力（例: 10 / 4）: ";
    if (!(std::cin >> a >> op >> b)) {
        std::cerr << "入力が不正です\n";
        return 1;
    }
    switch (op) {
        case '+':
            std::cout << add(a, b) << '\n';
            break;
        case '-':
            std::cout << sub(a, b) << '\n';
            break;
        case '*':
            std::cout << mul(a, b) << '\n';
            break;
        case '/':
            if (b == 0) {
                std::cerr << "ゼロでは割れません\n";
                return 1;
            }
            std::cout << div(a, b) << '\n';
            break;
        default:
            std::cerr << "未知の演算子です\n";
            return 1;
    }
}