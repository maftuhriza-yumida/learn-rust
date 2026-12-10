#include <iostream>
#include <string>
#include <optional>
#include <utility>

struct Point {
    int x;
    int y;
};

std::string classify(int n) {
    if (n < 0) return "negatif";
    if (n == 0) return "nol";
    if (n >= 1 && n <= 9) return "satu digit";
    if (n >= 10 && n <= 99) return "dua digit";
    return "lebih besar";
}

int main() {
    std::pair<int, const char*> pairs[] = { {1, "satuan"}, {2, "dua"} };
    for (const auto& [a, b] : pairs) {
        std::cout << a << " -> " << b << "\n";
    }

    Point p{3, 4};
    std::cout << "destructure = (" << p.x << ", " << p.y << ")\n";

    std::optional<int> value = 7;
    if (value && *value > 5) {
        std::cout << "big: " << *value << "\n";
    } else if (value) {
        std::cout << "small: " << *value << "\n";
    } else {
        std::cout << "none\n";
    }

    int a = 0;
    int b = 5;
    if (a == 0) {
        std::cout << "first zero\n";
    } else if (b == 0) {
        std::cout << "second zero\n";
    } else if (a == b) {
        std::cout << "equal\n";
    } else {
        std::cout << "other\n";
    }

    std::optional<Point> found = Point{5, 5};
    if (found) {
        if (found->x == found->y) {
            std::cout << "diagonal (" << found->x << ", " << found->y << ")\n";
        } else {
            std::cout << "point (" << found->x << ", " << found->y << ")\n";
        }
    } else {
        std::cout << "none\n";
    }

    for (int n : {-5, 0, 7, 42}) {
        std::cout << n << " -> " << classify(n) << "\n";
    }
}