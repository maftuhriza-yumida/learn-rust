#include <iomanip>
#include <iostream>

struct Vec2 {
    double x, y;
};

Vec2 operator+(const Vec2& a, const Vec2& b) {
    return {a.x + b.x, a.y + b.y};
}

Vec2 operator-(const Vec2& a) {
    return {-a.x, -a.y};
}

Vec2& operator+=(Vec2& a, const Vec2& b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

std::ostream& operator<<(std::ostream& os, const Vec2& v) {
    os << "Vec2 { x: " << std::fixed << std::setprecision(1) << v.x
       << ", y: " << v.y << " }";
    return os;
}

int main() {
    Vec2 a{1.0, 2.0};
    Vec2 b{3.0, -1.0};

    Vec2 c = a + b;
    Vec2 d = a;
    d += b;

    std::cout << "a + b = " << c << "\n";
    std::cout << "a + (-a) = " << (a + -a) << "\n";
    std::cout << "d after += = " << d << "\n";
    return 0;
}
