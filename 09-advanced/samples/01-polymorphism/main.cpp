#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>

constexpr double PI = 3.14159265358979323846;

struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual const char* name() const = 0;
};

struct Circle : Shape {
    double r;
    explicit Circle(double r) : r(r) {}
    double area() const override { return PI * r * r; }
    const char* name() const override { return "circle"; }
};

struct Square : Shape {
    double side;
    explicit Square(double side) : side(side) {}
    double area() const override { return side * side; }
    const char* name() const override { return "square"; }
};

template <typename T>
double total_generic(const std::vector<T>& items) {
    double sum = 0;
    for (const auto& s : items) sum += s.area();
    return sum;
}

double total_dynamic(const std::vector<std::unique_ptr<Shape>>& items) {
    double sum = 0;
    for (const auto& s : items) sum += s->area();
    return sum;
}

struct Shape2 {
    enum Kind { CIRCLE, SQUARE } kind;
    double value;
    double area() const {
        return kind == CIRCLE ? PI * value * value : value * value;
    }
};

int main() {
    std::vector<Circle> circles{Circle{1.0}, Circle{2.0}};
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "generic   = " << total_generic(circles) << "\n";

    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Square>(3.0));
    for (const auto& s : shapes) std::cout << "dyn       = " << s->name() << " " << s->area() << "\n";
    std::cout << "dyn total = " << total_dynamic(shapes) << "\n";

    Shape2 all[2] = { {Shape2::CIRCLE, 1.0}, {Shape2::SQUARE, 2.0} };
    double sum = 0;
    for (const auto& s : all) sum += s.area();
    std::cout << "enum      = " << sum << "\n";
    return 0;
}