#include <iostream>
#include <string>
#include <vector>

template <typename T>
int largest(const std::vector<T>& values) {
    T max = values.front();
    for (const auto& v : values) {
        if (v > max) max = v;
    }
    return static_cast<int>(max);
}

std::string summarize(int value) {
    return "<< " + std::to_string(value) + " >>";
}

struct Point {
    int x, y;
};

std::string summarize(const Point& p) {
    return "<< (" + std::to_string(p.x) + ", " + std::to_string(p.y) + ") >>";
}

template <typename T>
T combine(T left, T right) {
    return left + right;
}

int main() {
    std::vector<int> values{3, 9, 2, 7};
    std::cout << "largest = " << largest(values) << "\n";
    std::cout << "summary = " << summarize(42) << "\n";
    std::cout << "point = " << summarize(Point{1, 2}) << "\n";
    std::cout << "combine = " << combine(2, 3) << "\n";
    return 0;
}
